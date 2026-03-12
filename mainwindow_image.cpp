#include "mainwindow.h"
#include "ui_mainwindow.h"


/***
 * 一、图像处理模块FROSAC（直线交点） *
 ***/
//提取骨架
std::vector<cv::Point> MainWindow::extractSkeletonPoints(const cv::Mat& skeleton)
// 定义一个函数 extractSkeletonPoints，用于从骨架图像中提取骨架点
{
    std::vector<cv::Point> skeletonPoints;
    // 定义一个向量 skeletonPoints，用于存储骨架点

    int approxPoints = skeleton.rows * skeleton.cols * 0.05;
    // 计算预估的骨架点数，约为图像像素总数的 5%
    skeletonPoints.reserve(approxPoints > 1000 ? approxPoints : 1000);
    // 为向量预留空间，避免频繁的内存分配

    for (int y = 0; y < skeleton.rows; y++) {
        // 遍历图像的每一行
        const uchar* rowPtr = skeleton.ptr<uchar>(y);
        // 获取当前行的指针

        for (int x = 0; x < skeleton.cols; x++) {
            // 遍历图像的每一列
            if (rowPtr[x] == 255) {
                // 如果当前像素值为 255（白色），表示该点是骨架点
                skeletonPoints.emplace_back(x, y);
                // 将该点添加到向量中
            }
        }
    }

    // 按X轴坐标从小到大排序
    std::sort(skeletonPoints.begin(), skeletonPoints.end(), [](const cv::Point& a, const cv::Point& b) {
        return a.x < b.x; // 按x坐标升序排列
    });

    return skeletonPoints;
    // 返回存储骨架点的向量
}

//竖直中值过曝滤波
void MainWindow::calculateYCentroids(Mat& img, int threshold) {
    //对一张图像各列检查，确定各列是否有白色像素，若有仅将该列白色像素重心位置设为白色，完成图像骨骼化
    //threshold滤掉了过粗的列，是去除曝光的一种方式
    CV_Assert(img.channels() == 1 && img.type() == CV_8UC1); // 确保是单通道二值图

    Mat output = Mat::zeros(img.size(), CV_8UC1); // 创建全黑输出图像

    for (int x = 0; x < img.cols; ++x) {
        float sum_y = 0.0f;
        int count = 0;
        int y_min = img.rows; // 初始化最小值为最大可能y
        int y_max = 0;        // 初始化最大值为最小可能y

        // 遍历当前列x的所有y值，统计非零点并记录y的范围
        for (int y = 0; y < img.rows; ++y) {
            if (img.at<uchar>(y, x) > 0) {
                sum_y += y;
                count++;
                if (y < y_min) y_min = y; // 更新最小值
                if (y > y_max) y_max = y; // 更新最大值
            }
        }

        // 判断是否计算重心：非零点存在且y范围不超过阈值
        if (count > 0 && (y_max - y_min) <= threshold) {
            int y_center = static_cast<int>(sum_y / count);
            output.at<uchar>(y_center, x) = 255; // 重心设为白点
        }
    }

    img = output; // 将结果覆盖到原图
}

//frosac预处理
vector<cv::Point> MainWindow::frosac_preprocess(Mat original, QString originalFileName)
{
    // 定义一个函数 frosac_preprocess，用于对输入图像进行预处理
    // 转换为灰度图像
    Mat grayImg;
    // 定义一个矩阵 grayImg，用于存储灰度图像
    cvtColor(original, grayImg, COLOR_BGR2GRAY);
    // 将输入图像转换为灰度图像

    // 步骤2: 图像增强处理 (替代中值滤波)
    Mat adjusted;
    grayImg.convertTo(adjusted, CV_32F, 1.0/255.0);  // 转为浮点型[0,1]

    // 2.1 降低阴影 (伽马校正)
    float gamma = 6;
    cv::pow(adjusted, gamma, adjusted);

    // 2.2 提高对比度 (线性拉伸)
    double minVal, maxVal;
    cv::minMaxLoc(adjusted, &minVal, &maxVal);
    adjusted =18* (adjusted - minVal) / (maxVal - minVal);

    // 2.3 改变亮度
    float brightnessFactor = 3;
    adjusted = adjusted * brightnessFactor;

    // 2.4 突出显示 (非锐化掩蔽)
    Mat blurred;
    cv::GaussianBlur(adjusted, blurred, cv::Size(0, 0), 3);  // sigma=3
    Mat unsharpMask = adjusted - blurred;
    Mat highlighted = adjusted + unsharpMask * 36;

    // 裁剪到[0,1]范围并转回8UC1
    cv::Mat result = cv::Mat::zeros(highlighted.size(), CV_32F);
    result = cv::max(0.0f, cv::min(1.0f, highlighted));
    result.convertTo(result, CV_8U, 255);

    // 添加自适应阈值处理抑制反光
    Mat binaryImg;
    cv::adaptiveThreshold(result, binaryImg, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY_INV, 21, 5);
    // 区域掩模 (消除干扰区域)
    binaryImg(cv::Rect(0, 0, 90, 80)).setTo(0);
    //binaryImg(cv::Rect(405, 0, 295, 340)).setTo(0);
    binaryImg(cv::Rect(405, 0, 400, 360)).setTo(0);
    if(ui->cb_cap->isChecked()){
        binaryImg(cv::Rect(0, 720, 1280, 300)).setTo(0);
    }

    // 形态学闭运算修复断裂
    Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5,5));
    cv::morphologyEx(binaryImg, binaryImg, cv::MORPH_CLOSE, kernel);

    // 骨架提取
    Mat skeleton = binaryImg.clone();
    // 复制二值图像到 skeleton 中，用于骨架提取，同时去除曝光
    calculateYCentroids(skeleton, 30);

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString outputDir = sourceFileDir + QString("/preprocess_img\\%1").arg(originalFileName);
    QDir dir;
    if (!dir.mkpath(outputDir)) {
        qDebug() << "Failed to create directory:" << outputDir;
    }

    // 将灰度图像保存到指定目录
    imwrite((outputDir + "/gray_image.png").toStdString(), grayImg);
    // 将滤波后的图像保存到指定目录
    //imwrite((outputDir + "/filtered_image.png").toStdString(), filteredImg);
    // 将二值图像保存到指定目录
    imwrite((outputDir + "/binary_image.png").toStdString(), binaryImg);
    // 将开运算后的图像保存到指定目录
    //imwrite((outputDir + "/opened_image.png").toStdString(), openedImg);
    // 将骨架图像保存到指定目录
    imwrite((outputDir + "/skeleton_image.png").toStdString(), skeleton);
    vector<cv::Point> D = extractSkeletonPoints(skeleton);
    vector<float> angleChanges;
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    for (size_t i = 5; i < D.size()-5; ++i) {  // 5点间隔
        cv::Point2f v1 = D[i] - D[i-5];
        cv::Point2f v2 = D[i+5] - D[i];
        float angle = acos(v1.dot(v2)/(norm(v1)*norm(v2)+1e-6));
        angleChanges.push_back(fabs(angle));
    }
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    generateAngleChart(angleChanges, outputDir, "angle_chart.png");
    // 从骨架图像中提取骨架点(单像素宽度)，并存储在向量 D 中
    return D;
    // 返回存储骨架点的向量
}

//最小二乘法拟合直线
bool MainWindow::fitLineWithLeastSquares(const std::vector<cv::Point>& points, double& a, double& b, double& c)
{
    // 定义一个函数 fitLineWithLeastSquares，用于使用最小二乘法拟合直线
    if (points.size() < 2) return false;
    // 如果点数少于 2，无法拟合直线，返回 false

    cv::Vec4f line;
    // 定义一个四维向量 line，用于存储拟合直线的参数，收敛阈值0.01
    cv::fitLine(points, line, cv::DIST_L2, 0, 0.01, 0.01);
    // 使用最小二乘法拟合直线，返回直线的参数

    // line[0],line[1] 是方向向量，line[2],line[3] 是直线上一点
    a = line[1];  // 法向量的 x 分量
    // 将直线的法向量的 x 分量赋值给 a
    b = -line[0]; // 法向量的 y 分量
    // 将直线的法向量的 y 分量赋值给 b
    c = -(a * line[2] + b * line[3]);
    // 计算直线方程中的常数项 c

    return true;
    // 返回 true，表示拟合成功
}

//从点集 D 中随机选择两个不同的点
std::vector<cv::Point> MainWindow::selectTwoRandomPoints(const std::vector<cv::Point>& D) {
    // 定义一个函数 selectTwoRandomPoints，用于从向量 D 中随机选择两个不同的点
    std::vector<cv::Point> selectedPoints;
    // 定义一个向量 selectedPoints，用于存储随机选择的两个点

    if (D.size() < 2) {
        return selectedPoints; // 返回空 vector（点数不足）
        // 如果点数少于 2，返回空向量
    }

    // 使用 C++11 随机数引擎
    std::random_device rd;  // 随机设备种子
    // 创建一个随机设备，用于生成随机数种子
    std::mt19937 gen(rd()); // Mersenne Twister 随机数生成器
    // 创建一个 Mersenne Twister 随机数生成器，使用随机设备的种子
    std::uniform_int_distribution<> dist(0, D.size() - 1); // 均匀分布
    // 创建一个均匀分布，范围从 0 到 D.size() - 1

    // 随机选取第一个点
    int idx1 = dist(gen);
    // 生成一个随机索引，从向量 D 中选择第一个点
    selectedPoints.push_back(D[idx1]);
    // 将第一个点添加到向量 selectedPoints 中

    // 确保第二个点与第一个点不同
    int idx2;
    do {
        idx2 = dist(gen);
    } while (idx2 == idx1); // 避免重复选取同一个点
    // 生成一个随机索引，直到该索引与第一个点的索引不同
    selectedPoints.push_back(D[idx2]);
    // 将第二个点添加到向量 selectedPoints 中
    return selectedPoints;
    // 返回存储随机选择的两个点的向量
}

//点集D更新
bool MainWindow::update_D_(vector<cv::Point>& D, vector<cv::Point>& D_, vector<cv::Point>& D_next, MainWindow::Line line_temp, float& t)
{
    vector<cv::Point> Dtemp;
    vector<cv::Point> D_temp;
    for (Point point : D)
    {
        float distance;
        if (line_temp.is_curve) {
            float y_pred;
            if (line_temp.curve_degree == 3) {
                // 三次曲线距离计算: |y - (ax³ + bx² + cx + d)|
                y_pred = line_temp.a * point.x * point.x * point.x +
                         line_temp.b * point.x * point.x +
                         line_temp.c * point.x +
                         line_temp.d;
            } else {
                // 二次曲线距离计算: |y - (ax² + bx + c)|
                y_pred = line_temp.a * point.x * point.x + line_temp.b * point.x + line_temp.c;
            }
            distance = abs(point.y - y_pred);
        } else {
            // 直线距离计算: |ax + by + c| / √(a² + b²)
            distance = abs(line_temp.a * point.x + line_temp.b * point.y + line_temp.c) /
                       sqrt(line_temp.a * line_temp.a + line_temp.b * line_temp.b);
        }

        if (distance < t) {
            D_temp.emplace_back(point);
        } else {
            Dtemp.emplace_back(point);
        }
    }

    if (D_temp.size() > D_.size()) {
        D_next.swap(Dtemp);
        D_.swap(D_temp);
        return true;
    }
    return false;
}

//计算点集 D_ 中最小的 x 坐标
void MainWindow::calculateAverageX(const std::vector<cv::Point>& D_, vector<int>& x_min) {
    // 定义一个函数 calculateAverageX，用于计算点集 D_ 中最小的 x 坐标
    int min_x = INT_MAX;
    // 定义一个变量 min_x，初始化为整型最大值
    for (const auto& point : D_) {
        // 遍历点集 D_ 中的每个点
        min_x = min(min_x, point.x);
        // 更新最小的 x 坐标
    }
    x_min.emplace_back(min_x);
    // 将最小的 x 坐标添加到向量 x_min 中
    return;
    // 返回
}

//移除不连续异常点
vector<cv::Point> MainWindow::removeDiscontinuousOutliers(const vector<cv::Point>& points, int min_segment_size,  int boundary_threshold, bool isVertical) {
    if (points.size() <= min_segment_size) return points;

    // 保存原始索引，用于恢复顺序
    vector<pair<cv::Point, int>> points_with_index;
    for (int i = 0; i < points.size(); ++i) {
        points_with_index.emplace_back(points[i], i);
    }

    // 根据方向参数排序点集（垂直方向按y坐标）
    sort(points_with_index.begin(), points_with_index.end(), [isVertical](const auto& a, const auto& b) {
        if (isVertical) {
            return a.first.y < b.first.y; // 垂直方向排序关键修改
        } else {
            return a.first.x < b.first.x; // 兼容原x方向排序
        }
    });
    // 计算相邻点欧氏距离
    vector<double> distances;
    for (size_t i = 1; i < points_with_index.size(); ++i) {
        double dx = points_with_index[i].first.x - points_with_index[i-1].first.x;
        double dy = points_with_index[i].first.y - points_with_index[i-1].first.y;
        distances.push_back(sqrt(dx*dx + dy*dy));
    }

    // 计算距离阈值（均值+2倍标准差）
    // double mean_dist = accumulate(distances.begin(), distances.end(), 0.0) / distances.size();
    // double std_dist = 0.0;
    // for (double d : distances) std_dist += pow(d - mean_dist, 2);
    // std_dist = sqrt(std_dist / distances.size());
    // double threshold = mean_dist + 2 * std_dist;

    // 分割为连续段并保留所有达标段
    vector<vector<pair<cv::Point, int>>> segments;
    vector<pair<cv::Point, int>> current_segment = {points_with_index[0]};

    for (size_t i = 1; i < points_with_index.size(); ++i) {
        if (distances[i-1] <= 2) {
            current_segment.push_back(points_with_index[i]);
        } else {
            segments.push_back(current_segment);
            current_segment = {points_with_index[i]};
        }
    }
    segments.push_back(current_segment);

    // 处理边界区段检查
    if (segments.size() > 1) {
        // 检查最左/上侧段与相邻段的距离
        auto& first_seg = segments[0];
        auto& second_seg = segments[1];
        cv::Point first_end = first_seg.back().first;
        cv::Point second_start = second_seg.front().first;
        double dx = first_end.x - second_start.x;
        double dy = first_end.y - second_start.y;
        double distance = sqrt(dx*dx + dy*dy);
        if (distance >= boundary_threshold) {
            segments.erase(segments.begin());
        }

        // 检查最右/下侧段与相邻段的距离
        if (segments.size() > 1) {
            auto& last_seg = segments.back();
            auto& prev_seg = segments[segments.size() - 2];
            cv::Point prev_end = prev_seg.back().first;
            cv::Point last_start = last_seg.front().first;
            dx = prev_end.x - last_start.x;
            dy = prev_end.y - last_start.y;
            distance = sqrt(dx*dx + dy*dy);
            if (distance >= boundary_threshold) {
                segments.pop_back();
            }
        }
    }

    // 合并所有有效段并恢复原始顺序
    vector<pair<cv::Point, int>> merged;
    for (const auto& seg : segments) {
        merged.insert(merged.end(), seg.begin(), seg.end());
    }
    // sort(merged.begin(), merged.end(), [](const auto& a, const auto& b) {
    //     return a.second < b.second; // 按原始索引排序
    // });

    // 提取结果点集
    vector<cv::Point> result;
    for (const auto& p : merged) {
        result.push_back(p.first);
    }

    return result;
}

//FROSAC核心算法
vector<MainWindow::Line> MainWindow::FROSAC(vector<Point>& D, vector<vector<Point>>& D_vec) {
    // 定义一个函数 FROSAC，用于执行 FROSAC 算法
    // 定义 FROSAC 算法的超参数
    float alpha = 0.5, t = 3.0;
    // 定义参数 alpha 和阈值 t
    int Nf = 200, min_point = 4;
    // 定义迭代次数 Nf 和最小点数 min_point(拟合直线所需的最小点数)
    vector<MainWindow::Line> lines;
    // 定义一个向量 lines，用于存储拟合的直线
    vector<int> x_min;
    // 定义一个向量 x_min，用于存储每个拟合直线的最小 x 坐标
    int index = 4;
    // 定义迭代次数 index 也即为要找到的直线数量
    //压缩处理域，集中于坡口附近
    while (D.size() >= min_point && index != 0) {
        // 当点集 D 的点数大于等于 5 且迭代次数不为 0 时，继续迭代
        LOGDEBUG << D.size();
        // 输出点集 D 的点数
        vector<Point> D_;
        // 定义一个向量 D_，用于存储当前拟合直线的内点
        MainWindow::Line line_best;
        // 定义一个 Line 结构体变量 line_best，用于存储当前最优的直线
        vector<Point> D_next;
        // 定义一个向量 D_next，用于存储下一次迭代的点集
        for (int inter = 0; inter < Nf; ++inter) {
            // 进行 Nf 次迭代，找到一条直线
            MainWindow::Line line_temp;
            line_temp.a = 0.0f;
            line_temp.b = 0.0f;
            line_temp.c = 0.0f;
            line_temp.d = 0.0f;
            line_temp.curve_degree = 1;
            line_temp.is_curve = false;
            // 定义一个 Line 结构体变量 line_temp，用于存储当前迭代的直线
            vector<Point> points;
            // 定义一个向量 points，用于存储随机选择的点
            if(D_.empty()) {
                points = selectTwoRandomPoints(D);
                // 如果 D_ 为空，从点集 D 中随机选择两个点
            }
            else {
                points = selectTwoRandomPoints(D_);
                // 否则，从点集 D_ 中随机选择两个点
            }
            fitLineWithLeastSquares(points, line_temp.a, line_temp.b, line_temp.c);
            // 使用最小二乘法拟合直线
            if(update_D_(D, D_, D_next, line_temp, t)) {
                // 如果更新成功
                line_best.a = line_temp.a;
                // 将当前迭代的直线的系数 a 赋值给 line_best
                line_best.b = line_temp.b;
                // 将当前迭代的直线的系数 b 赋值给 line_best
                line_best.c = line_temp.c;
                // 将当前迭代的直线的系数 c 赋值给 line_best
                line_best.d = 0.0f;
                line_best.curve_degree = 1;
                line_best.is_curve = false;
            }
        }
        calculateAverageX(D_, x_min);
        // 计算当前拟合直线的内点的最小 x 坐标，并添加到向量 x_min 中
        D_vec.emplace_back(D_);
        D.swap(D_next);
        // 将 D_next 赋值给 D，作为下一次迭代的点集
        lines.emplace_back(line_best);
        // 将当前最优的直线添加到向量 lines 中
        --index;
        // 迭代次数减 1
    }

    std::vector<size_t> indices(x_min.size());
    // 定义一个向量 indices，用于存储向量 x_min 的索引
    std::iota(indices.begin(), indices.end(), 0);
    // 初始化向量 indices，从 0 开始递增

    std::sort(indices.begin(), indices.end(), [&x_min](size_t i, size_t j) {
        return x_min[i] < x_min[j]; // 按 x_min 升序排序
        // 对向量 indices 进行排序，按向量 x_min 中的元素升序排序
    });

    std::vector<MainWindow::Line> sorted_lines;
    std::vector<vector<Point>> sorted_D_;
    // 定义一个向量 sorted_lines，用于存储从左到右排序后的直线
    for (auto i : indices) {
        vector<Point> cleaned_points;

        if(abs(lines[i].a/lines[i].b) <= 2){
            // 去除较平直线上的不连续离群点
            cleaned_points = removeDiscontinuousOutliers(D_vec[i], 10, 30, false);
        }else{
            // 去除较垂直直线上的不连续离群点
            cleaned_points = removeDiscontinuousOutliers(D_vec[i], 10, 30, true);
        }

        // 此处针对V口倒角间距设置
        if (abs(lines[i].a/lines[i].b)<0.2 && cleaned_points.size() < 70) continue;

        D_vec[i] = std::move(cleaned_points);

        sorted_lines.push_back(lines[i]);

        sorted_D_.push_back(D_vec[i]);
    }
    D_vec = sorted_D_;
    lines = sorted_lines;
    // 将排序后的直线赋值给向量 lines
    for (MainWindow::Line line : lines) {
        LOGDEBUG << line.a << "x+" << line.b << "y+" << line.c;
        // 输出每条直线的系数
    }
    return lines;
    // 返回存储拟合直线的向量
}

// 绘制二次曲线到图像
void MainWindow::drawLines(const cv::Mat& image, const std::vector<Line>& lines, const std::string& originalImagePath,
                           cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb,
                           const cv::Scalar& color, int thickness)
{
    // 创建原图的副本用于绘制
    cv::Mat copiedImage = image.clone();

    // 提取原图文件名
    fs::path originalPath(originalImagePath);
    std::string fileName = originalPath.filename().string();

    // 目标文件夹路径
    fs::path targetDir((sourceFileDir+"/img2").toStdString());

    // 创建目标文件夹（如果不存在）
    if (!fs::exists(targetDir)) {
        fs::create_directories(targetDir);
    }
    // 遍历所有直线对象
    for (const auto& line : lines) {
        // 声明两个点变量，用于存储直线与图像边界的交点
        cv::Point pt1, pt2;

        // 处理垂直线情况 (当直线方程中b值接近0时)
        // Line结构体应该包含a, b, c三个成员，表示直线方程ax + by + c = 0
        if (std::abs(line.b) < 1e-5) {
            // 垂直线方程：x = -c/a
            double x = -line.c / line.a;
            // 垂直线与图像上下边界的交点
            pt1 = cv::Point(static_cast<int>(x), 0);           // 上边界交点 (x, 0)
            pt2 = cv::Point(static_cast<int>(x), image.rows);   // 下边界交点 (x, 图像高度)
        }
        // 处理水平线情况 (当直线方程中a值接近0时)
        else if (std::abs(line.a) < 1e-5) {
            // 水平线方程：y = -c/b
            double y = -line.c / line.b;
            // 水平线与图像左右边界的交点
            pt1 = cv::Point(0, static_cast<int>(y));           // 左边界交点 (0, y)
            pt2 = cv::Point(image.cols, static_cast<int>(y));  // 右边界交点 (图像宽度, y)
        }
        // 一般情况 (非水平非垂直线)
        else {
            // 先计算直线与图像左右边界(x=0和x=cols)的交点
            pt1 = cv::Point(0, static_cast<int>((-line.c) / line.b)); // x=0时的y值
            pt2 = cv::Point(image.cols,                               // x=cols时的y值
                            static_cast<int>((-line.a * image.cols - line.c) / line.b));

            // 检查计算出的交点是否在图像范围内
            // 如果任意一点的y坐标超出图像高度范围[0, rows)
            if (pt1.y < 0 || pt1.y >= image.rows ||
                pt2.y < 0 || pt2.y >= image.rows) {
                // 重新计算直线与图像上下边界(y=0和y=rows)的交点
                pt1 = cv::Point(static_cast<int>((-line.c) / line.a), 0); // y=0时的x值
                pt2 = cv::Point(static_cast<int>((-line.b * image.rows - line.c) / line.a),
                                image.rows); // y=rows时的x值
            }
        }
        // 使用OpenCV的line函数绘制直线
        cv::line(copiedImage, pt1, pt2, color, thickness);
    }
    // 新增：绘制四个角点
    cv::circle(copiedImage, cv::Point(lt.x, lt.y), 6, cv::Scalar(0, 255, 255), -1);  // 黄色 - lt
    cv::putText(copiedImage, "lt", cv::Point(lt.x + 10, lt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 255), 2);

    cv::circle(copiedImage, cv::Point(rt.x, rt.y), 6, cv::Scalar(0, 255, 0), -1);    // 绿色 - rt
    cv::putText(copiedImage, "rt", cv::Point(rt.x + 10, rt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 0), 2);

    cv::circle(copiedImage, cv::Point(lb.x, lb.y), 6, cv::Scalar(255, 0, 0), -1);    // 蓝色 - lb
    cv::putText(copiedImage, "lb", cv::Point(lb.x + 10, lb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 0), 2);

    cv::circle(copiedImage, cv::Point(rb.x, rb.y), 6, cv::Scalar(255, 0, 255), -1);  // 紫色 - rb
    cv::putText(copiedImage, "rb", cv::Point(rb.x + 10, rb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 255), 2);
    // 保存绘制后的图像到目标路径
    cv::imwrite((targetDir / fileName).string(), copiedImage);
}
//计算交点
cv::Point2f MainWindow::computeIntersection(const MainWindow::Line& line1, const MainWindow::Line& line2) {
    // 直线与直线相交 (degree=1)
    if (line1.curve_degree == 1 && line2.curve_degree == 1) {
        // 直线方程: a1x + b1y + c1 = 0
        double det = line1.a * line2.b - line2.a * line1.b;
        if (std::abs(det) < 1e-8) return cv::Point2f(-1, -1); // 平行或重合
        double x = (line1.b * line2.c - line2.b * line1.c) / det;
        double y = (line2.a * line1.c - line1.a * line2.c) / det;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 直线与二次曲线相交 (1+2)
    else if (line1.curve_degree == 1 && line2.curve_degree == 2) {
        // line1: y = ( -a1x - c1 ) / b1
        // line2: y = a2x² + b2x + c2
        if (std::abs(line1.b) < 1e-8) return cv::Point2f(-1, -1);
        double a = line2.a;
        double b = line2.b + line1.a / line1.b;
        double c = line2.c + line1.c / line1.b;
        double discriminant = b*b - 4*a*c;
        if (discriminant < 0) return cv::Point2f(-1, -1);
        double sqrtD = std::sqrt(discriminant);
        double x = (-b + sqrtD) / (2*a); // 取右侧交点
        double y = (-line1.a * x - line1.c) / line1.b;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 直线与三次曲线相交 (1+3)
    else if (line1.curve_degree == 1 && line2.curve_degree == 3) {
        // line1: y = ( -a1x - c1 ) / b1
        // line2: y = a2x³ + b2x² + c2x + d2
        if (std::abs(line1.b) < 1e-8) return cv::Point2f(-1, -1);
        double a = line2.a;
        double b = line2.b;
        double c = line2.c + line1.a / line1.b;
        double d = line2.d + line1.c / line1.b;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = (-line1.a * x - line1.c) / line1.b;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    // 二次曲线与直线相交 (2+1)
    else if (line1.curve_degree == 2 && line2.curve_degree == 1) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 二次曲线与二次曲线相交 (2+2)
    else if (line1.curve_degree == 2 && line2.curve_degree == 2) {
        // 曲线方程: y = a1x² + b1x + c1 与 y = a2x² + b2x + c2
        double a = line1.a - line2.a;
        double b = line1.b - line2.b;
        double c = line1.c - line2.c;
        double discriminant = b*b - 4*a*c;
        if (discriminant < 0) return cv::Point2f(-1, -1);
        double sqrtD = std::sqrt(discriminant);
        double x = (-b + sqrtD) / (2*a); // 取右侧交点
        double y = line1.a * x*x + line1.b * x + line1.c;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 二次曲线与三次曲线相交 (2+3)
    else if (line1.curve_degree == 2 && line2.curve_degree == 3) {
        // 曲线方程: a1x² + b1x + c1 = a2x³ + b2x² + c2x + d2
        double a = line2.a;
        double b = line2.b - line1.a;
        double c = line2.c - line1.b;
        double d = line2.d - line1.c;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = line1.a * x*x + line1.b * x + line1.c;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    // 三次曲线与直线相交 (3+1)
    else if (line1.curve_degree == 3 && line2.curve_degree == 1) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 三次曲线与二次曲线相交 (3+2)
    else if (line1.curve_degree == 3 && line2.curve_degree == 2) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 三次曲线与三次曲线相交 (3+3)
    else if (line1.curve_degree == 3 && line2.curve_degree == 3) {
        // 曲线方程: a1x³ + b1x² + c1x + d1 = a2x³ + b2x² + c2x + d2
        double a = line1.a - line2.a;
        double b = line1.b - line2.b;
        double c = line1.c - line2.c;
        double d = line1.d - line2.d;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = line1.a * x*x*x + line1.b * x*x + line1.c * x + line1.d;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    return cv::Point2f(-1, -1); // 无效类型组合
}

//找到焊缝所处大致区域，解决直缝两边线不直的问题
std::vector<cv::Point> MainWindow::compressPoints(vector<cv::Point>& allPoints){
    if (allPoints.empty()) {
        return std::vector<cv::Point>();
    }
    // 2. 按x坐标排序
    std::sort(allPoints.begin(), allPoints.end(),
              [](const cv::Point& a, const cv::Point& b) {
                  return a.x < b.x;
              });

    int center = allPoints.size() / 2;  // 默认中心

    // 3. 滑动窗口检测凹陷
    const int step = 50;
    const int margin = 3;  // 直线下方容差
    int left = 0;
    int right = allPoints.size() - 1;


    while (left < right) {
        cv::Point A = allPoints[left];
        cv::Point B = allPoints[right];

        // 跳过垂直情况
        if (B.x == A.x) {
            left += step;
            right -= step;
            continue;
        }

        // 计算直线参数：y = kx + b
        double k = static_cast<double>(B.y - A.y) / (B.x - A.x);
        double b = A.y - k * A.x;

        // 检测凹陷点
        std::vector<cv::Point> belowPoints;
        for (int i = left + 1; i < right; i++) {
            const cv::Point& pt = allPoints[i];
            double y_line = k * pt.x + b;
            if (pt.y > (y_line + margin)) {
                belowPoints.push_back(pt);
            }
        }

        // 如果找到凹陷点，计算中心位置
        if (!belowPoints.empty()) {
            double sum_x = 0.0;
            for (const auto& pt : belowPoints) {
                sum_x += pt.x;
            }
            center = static_cast<int>(sum_x / belowPoints.size());
            break;
        }

        left += step;
        right -= step;
    }

    // 4. 以center为中心设置400像素宽的ROI
    const int roi_w = 450;
    int x_start = std::max(center - roi_w / 2, 0);
    int x_end = std::min<int>(center + roi_w /2, allPoints.size());

    // 确保ROI宽度
    if (x_end - x_start < roi_w) {
        x_start = std::max(x_end - roi_w, 0);
    }

    vector<Point> compressedD;
    for (const auto& point : allPoints) {
        if (point.x >= x_start && point.x <= x_end) {
            compressedD.push_back(point);
        }
    }

    return compressedD;
}

void MainWindow::on_pb_FROSAC_clicked()
{
    m_img2InitialOrder.clear();
    // 定义图片目录路径
    fs::path imageDir = (sourceFileDir+"/img").toStdString();
    if (!fs::exists(imageDir) || !fs::is_directory(imageDir)) {
        cerr << "指定的图片目录不存在!" << endl;
        return;
    }

    // 清空保存目录下的所有图片
    QDir dir(sourceFileDir+"/img2");
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        foreach(QString file, files) {
            dir.remove(file);
        }
        LOGDEBUG << "Cleared all images in img2 directory";
    }

    QDir preprocessDir(sourceFileDir+"/preprocess_img");
    if (preprocessDir.exists()) {
        // 获取所有子目录（排除.和..）
        QStringList subDirs = preprocessDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        foreach (QString subDirName, subDirs) {
            QDir subDir(preprocessDir.filePath(subDirName));
            // 递归删除子目录及其所有内容
            if (subDir.removeRecursively()) {
                LOGDEBUG << "Deleted subdirectory: " << subDirName;
            } else {
                LOGDEBUG << "Failed to delete subdirectory: " << subDirName;
            }
        }
        LOGDEBUG << "Cleared all subdirectories in preprocess_img directory";
    }

    nlohmann::json_abi_v3_12_0::json outputJson;
    outputJson["pose"] = nlohmann::json_abi_v3_12_0::json::array();
    //vector<vector<double>> poses; // 定义用于存储位姿信息的变量

    // 遍历目录中的所有图片
    for (const auto& entry : fs::directory_iterator(imageDir)) {
        if (entry.is_regular_file() && (entry.path().extension() == ".png" || entry.path().extension() == ".jpg" || entry.path().extension() == ".jpeg")) {
            // 读取图像
            Mat original = imread(entry.path().string(), IMREAD_COLOR);
            if (original.empty()) {
                cerr << "无法加载图像: " << entry.path().string() << endl;
                continue;
            }
            std::string imagePath = entry.path().string();
            // 提取文件名中的位姿信息
            QString fileName = QString::fromStdWString(entry.path().stem().wstring());
            LOGDEBUG <<"文件名：" <<fileName;
            QStringList poseList = fileName.split(',');

            bool validpose = false;
            bool validjson = false;
            vector<double> currentpose;
            vector<vector<Point>> D_vec;
            vector<cv::Point> D = frosac_preprocess(original, fileName);

            if(ui->cb_V->isChecked()) {D = compressPoints(D);}
            vector<Line> lines = FROSAC(D, D_vec);
            int lineCount = lines.size();
            if(lineCount >= 4){
                continue;
            }

            // 选择每个区域的一个交点
            cv::Point2f lt, rt, lb, rb;
            auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

            //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
            //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
            if(ui->cb_cap->isChecked())
            {
                int n = static_cast<int>(lines.size());

                if(n >= 2 && ui->cb_Ll->isChecked())
                {
                    // 左搭接
                    const auto& base = D_vec[n - 1];
                    const auto& adj  = D_vec[n - 2];
                    int adj_len = static_cast<int>(adj.size());

                    // rb：抛弃前4个噪声点，取 index=4
                    int rb_idx = std::min(4, static_cast<int>(base.size()) - 1);
                    rb = static_cast<cv::Point2f>(base[rb_idx]);
                    lb = static_cast<cv::Point2f>(adj.back());
                    lt = static_cast<cv::Point2f>(adj.front());
                    int rt_idx = std::min(rb_idx + adj_len,
                                          static_cast<int>(base.size()) - 1);
                    rt = static_cast<cv::Point2f>(base[rt_idx]);

                }
                else if(n >= 2 && ui->cb_Lr->isChecked())
                {
                    // 右搭接
                    const auto& base = D_vec[0];
                    const auto& adj  = D_vec[1];
                    int adj_len = static_cast<int>(adj.size());
                    lb = static_cast<cv::Point2f>(base.back());
                    rb = static_cast<cv::Point2f>(adj.front());
                    rt = static_cast<cv::Point2f>(adj.back());
                    int lt_idx = std::max(0, static_cast<int>(base.size()) - 1 - adj_len);
                    lt = static_cast<cv::Point2f>(base[lt_idx]);

                }
            }else if(lines.size()==4){
                double a2=0.0 , a3=0.0;
                for(const auto &point:D_vec[2]){
                    a2 += point.x;
                }
                for(const auto &point:D_vec[3]){
                    a3 += point.x;
                }
                a2 /= D_vec[2].size();
                a3 /= D_vec[2].size();
                if(a2>a3){
                    std::swap(lines[2],lines[3]);
                    std::swap(D_vec[2],D_vec[3]);
                }
                lt = computeIntersection(lines[0], lines[1]);
                rt = computeIntersection(lines[0], lines[lineCount-1]);
                auto minIt = std::min_element(D_vec[3].begin(), D_vec[3].end(), compareX);
                rb = static_cast<cv::Point2f>(*minIt); // 解引用迭代器并转换类型
                auto maxIt = std::max_element(D_vec[1].begin(), D_vec[1].end(), compareX);
                lb = static_cast<cv::Point2f>(*maxIt); // 解引用迭代器并转换类型
            } else if(lines.size()==3){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
                if(D_vec[0].size()>200 && D_vec[2].size()>300){
                    cv::Point2f L = D_vec[0].back();
                    cv::Point2f R = D_vec[2].front();
                    if(L.y > R.y){
                        lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[2][0+D_vec[1].size()];
                        rb = lb;
                    }
                }else{
                    cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                    lt = computeIntersection(lines[0], lines[1]);
                    //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                    lb = computeIntersection(lines[1], lines[lineCount-1]);
                    rt = computeIntersection(lines[lineCount-1], lines[0]);
                    //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                    rb = lb;
                }
            }else if(lines.size()==2){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[1].front();
                if(abs(L.x-R.x) >= 100){
                    continue;
                }else{
                    if(L.y>R.y){
                        lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[1][0+int(cv::norm(L-R))];
                        rb = lb;
                    }
                }
            }
            if (!(1280>lb.x && 1024 > lb.y && 1280 >rb.x  && 1024 >rb.y &&lb.x > 0 && lb.y > 0 && rb.x > 0 && rb.y > 0)){
                continue;
            }


            LOGDEBUG<<"图片位姿"<<poseList;
            double x = poseList[0].toDouble();
            double y = poseList[1].toDouble();
            double z = poseList[2].toDouble();
            double Rx = poseList[3].toDouble();
            double Ry = poseList[4].toDouble();
            double Rz = poseList[5].toDouble();
            QVector3D base_coord(x * 1000, y * 1000, z * 1000);
            //currentpose = {x, y, z, Rx, Ry, Rz};

            nlohmann::json currentPoseGroup = nlohmann::json::array();

            auto isValidPoint = [&](const cv::Point2f& pt){
                return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
            };

            // 转换并存储四个点 =======================
            auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
                if (isValidPoint(pt)) {
                    // 转换像素坐标为空间坐标
                    QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                    // 解析结果并转换为米单位
                    QStringList coords = result.remove("(").remove(")").split(",");
                    if (coords.size() == 3) {
                        double x = coords[0].toDouble() / 1000.0;
                        double y = coords[1].toDouble() / 1000.0;
                        double z = coords[2].toDouble() / 1000.0;

                        // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                        nlohmann::json pointData = nlohmann::json::array();
                        pointData.push_back(x);
                        pointData.push_back(y);
                        pointData.push_back(z);
                        pointData.push_back(Rx);
                        pointData.push_back(Ry);
                        pointData.push_back(Rz);
                        pointData.push_back(label);

                        currentPoseGroup.push_back(pointData);
                    }
                }
            };

            // 转换四个点
            convertAndAddPoint(lt, "LT");
            convertAndAddPoint(rt, "RT");
            convertAndAddPoint(lb, "LB");
            convertAndAddPoint(rb, "RB");

            // 如果成功转换了所有四个点，添加到JSON
            if (currentPoseGroup.size() == 4) {
                auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
                {
                    if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                        return std::nullopt;

                    QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                    QStringList c = q.remove('(').remove(')').split(',');
                    if (c.size() != 3) return std::nullopt;

                    return cv::Point3d(c[0].toDouble() / 1000.0,
                                       c[1].toDouble() / 1000.0,
                                       c[2].toDouble() / 1000.0);
                };
                //第二部分写入的方法
                auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                    nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                    // 检查是否存在相同label的元素
                    for (auto& item : currentPoseGroup) {
                        // 假设label存储在json对象的最后一个元素
                        if (item.size() > 0 && item.back() == label) {
                            item = j;  // 覆盖原数据
                            break;
                        }
                    }
                };
                //转换
                std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
                std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
                std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
                std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
                //保证和原来的代码一致，改个名
                cv::Point3d LT = *lt3;
                cv::Point3d RT = *rt3;
                cv::Point3d LB = *lb3;
                cv::Point3d RB = *rb3;
                //返回都有效的情况下进行放缩
                if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                    //计算两段各自长度，根据搭接类型进行调节
                    double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                    double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                    if (ui->cb_Ll->isChecked())
                    {
                        // 让 RT-RB 的距离 = LB-LT 的距离
                        double targetLen = LB2LT;
                        double curLen    = RB2RT;
                        if (curLen > 1e-6)          // 避免除零
                        {
                            double scale = targetLen / curLen;
                            RT = RB + (RT - RB) * scale;
                        }
                    }else if (ui->cb_Lr->isChecked())
                    {
                        double targetLen = RB2RT;
                        double curLen    = LB2LT;
                        if (curLen > 1e-6)
                        {
                            double scale = targetLen / curLen;
                            LT = LB + (LT - LB) * scale;
                        }
                    }
                }
                //插入到局部文本
                appendPose(LT, "LT");
                appendPose(RT, "RT");
                appendPose(LB, "LB");
                appendPose(RB, "RB");
                outputJson["pose"].push_back(currentPoseGroup);
                //drawGlobalWeldCurve(original, imagePath, lt, rt, lb, rb, D_vec, lines);
                drawLines(original, lines, imagePath, lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);
            }
        }
    }

    QFile jsonFile(m_jsonFilePath);
    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        jsonFile.resize(0); // 显式清空文件内容
        QTextStream out(&jsonFile);
        out << QString::fromStdString(outputJson.dump(4)) << endl;
        jsonFile.close();
        LOGDEBUG << "轨迹文件已保存：" << m_jsonFilePath;
        LOGDEBUG << "写入 JSON 数据结构: " << outputJson["pose"].size() << " 组位姿数据";
    } else {
        LOGDEBUG << "无法打开轨迹文件：" << m_jsonFilePath;
    }

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "/img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 设置文件过滤规则（仅文件、非符号链接、可读）
    img2Dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::Readable);

    // 4. 图像格式过滤
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp" << "*.gif" << "*.tiff" << "*.svg";
    img2Dir.setNameFilters(filters);

    // 5. 获取文件列表（按名称）
    foreach (const QString& fileName, img2Dir.entryList(filters, img2Dir.filter(), QDir::Time | QDir::Reversed)) {
        m_img2InitialOrder.append(img2Dir.filePath(fileName)); // 转换为绝对路径
    }
    img2ImageList = m_img2InitialOrder;
}




/***
 * 二、图像处理模块FROSAC2(找拐点) *
 ***/
//解三次方程
std::vector<double> MainWindow::solveCubicEquation(double a, double b, double c, double d) {
    std::vector<double> roots;
    if (std::abs(a) < 1e-12) { // 降为二次方程
        if (std::abs(b) < 1e-12) { // 降为一次方程
            if (std::abs(c) > 1e-12) roots.push_back(-d / c);
            return roots;
        }
        double disc = c*c - 4*b*d;
        if (disc < 0) return roots;
        double sqrt_disc = std::sqrt(disc);
        roots.push_back((-c + sqrt_disc) / (2*b));
        roots.push_back((-c - sqrt_disc) / (2*b));
        return roots;
    }

    // 标准三次方程求解 (Cardano公式)
    double p = (3*a*c - b*b) / (3*a*a);
    double q = (2*b*b*b - 9*a*b*c + 27*a*a*d) / (27*a*a*a);
    double discriminant = q*q/4 + p*p*p/27;

    if (discriminant > 0) { // 一个实根
        double u = std::cbrt(-q/2 + std::sqrt(discriminant));
        double v = std::cbrt(-q/2 - std::sqrt(discriminant));
        roots.push_back(u + v - b/(3*a));
    } else if (std::abs(discriminant) < 1e-8) { // 三个实根，其中两个相等
        double u = std::cbrt(-q/2);
        roots.push_back(2*u - b/(3*a));
        roots.push_back(-u - b/(3*a));
    } else { // 三个不同实根
        double theta = std::acos(-q/(2*std::sqrt(-p*p*p/27)));
        double r = 2*std::sqrt(-p/3);
        roots.push_back(r*std::cos(theta/3) - b/(3*a));
        roots.push_back(r*std::cos((theta + 2*M_PI)/3) - b/(3*a));
        roots.push_back(r*std::cos((theta - 2*M_PI)/3) - b/(3*a));
    }
    return roots;
}

//处理输出JSON
void MainWindow::processOutputJson(vector<vector<double>> poses)
{
    std::string inputPath = (sourceFileDir+"/output.json").toStdString();
    std::string outputPath = (sourceFileDir+"/GetWavePoint_exe\\converted_weld_data.json").toStdString();
    try {
        // 读取 input.json 文件
        std::ifstream inputFile(inputPath);
        if (!inputFile.is_open()) {
            qDebug() << "无法打开输入文件";
            return;
        }
        nlohmann::json inputJson;
        inputFile >> inputJson;

        // 准备输出 JSON
        nlohmann::json outputJson;
        outputJson["pose"] = nlohmann::json::array();


        int poseIndex = 0; // 用于索引 poses 中的位姿信息

        // 遍历每个点序列
        for (const auto& poseGroup : inputJson["pose"]) {
            poseIndex = poseIndex+1; // 用于索引 poses 中的位姿信息
            if (poseIndex >= poses.size()){
                break;
            }
            nlohmann::json newPoseGroup = nlohmann::json::array();
            for (const auto& point : poseGroup) {
                double u = point[0].get<double>();
                double v = point[1].get<double>();
                std::string label = point[2].get<std::string>();

                // 假设 base_coord、rx_rel_rad、ry_rel_rad、rz_rel_rad 已知
                // 从 poses 中获取位姿信息
                LOGDEBUG<<poses[poseIndex];
                double rx_rel_rad = poses[poseIndex][3];
                double ry_rel_rad = poses[poseIndex][4];
                double rz_rel_rad = poses[poseIndex][5];
                float x = poses[poseIndex][0];
                float y = poses[poseIndex][1];
                float z = poses[poseIndex][2];
                QVector3D base_coord(x, y, z);


                // 调用 pt2World 方法进行转换
                QString result = ptworld->pt2World(u, v, base_coord, rx_rel_rad, ry_rel_rad, rz_rel_rad);

                // 解析结果
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble()/1000.0;
                    double y = coords[1].toDouble()/1000.0;
                    double z = coords[2].toDouble()/1000.0;

                    // 构建新的点
                    nlohmann::json newPoint = {x, y, z, rx_rel_rad, ry_rel_rad, rz_rel_rad, label};
                    newPoseGroup.push_back(newPoint);
                }
            }
            outputJson["pose"].push_back(newPoseGroup);
        }

        // 保存输出文件
        std::ofstream outputFile(outputPath);
        if (outputFile.is_open()) {
            outputFile << std::setw(4) << outputJson << std::endl;
            outputFile.close();
        }
    } catch (const std::exception& e) {
        qDebug() << "处理 JSON 文件时出错: " << e.what();
    }
}
//检测角点
vector<int> MainWindow::detectCornerPoints(const vector<cv::Point>& points)
{
    vector<int> cornerIndices;
    if (points.size() < 10) return cornerIndices;

    vector<float> angleChanges;
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    for (size_t i = 5; i < points.size()-5; ++i) {  // 5点间隔
        cv::Point2f v1 = points[i] - points[i-5];
        cv::Point2f v2 = points[i+5] - points[i];
        float angle = acos(v1.dot(v2)/(norm(v1)*norm(v2)+1e-6));
        angleChanges.push_back(fabs(angle));
        LOGDEBUG << i << " " << angle;
    }
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }

    // 自适应阈值计算
    float mean = accumulate(angleChanges.begin(), angleChanges.end(), 0.0f)/angleChanges.size();
    float stddev = sqrt(accumulate(angleChanges.begin(), angleChanges.end(), 0.0f,
                                   [mean](float acc, float val) { return acc + pow(val - mean, 2); })/angleChanges.size());
    float threshold = mean + 1.2* stddev;
    // 获取候选拐点
    vector<pair<int, float>> candidates;
    for (size_t i = 0; i < angleChanges.size(); ++i) {
        if (angleChanges[i] > threshold) {
            candidates.emplace_back(i, angleChanges[i]); // 还原索引
        }
    }

    // 非极大值抑制
    sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    vector<int> selected;
    for (const auto& cand : candidates) {
        selected.push_back(cand.first);
        if (selected.size() >= 6) break; // 最多选择6个点
    }

    // 按x坐标排序
    sort(selected.begin(), selected.end(), [&points](int a, int b) { return points[a].x < points[b].x; });
    return selected;
}
//多项式拟合
void MainWindow::polyfit(const cv::Mat& x, const cv::Mat& y, int degree, cv::Mat& coeffs) {
    CV_Assert(x.rows == y.rows && x.cols == 1 && y.cols == 1);
    CV_Assert(degree >= 1 && degree <= x.rows - 1);

    int n = x.rows;
    int m = degree + 1;
    cv::Mat A(n, m, CV_64F);

    // 构造范德蒙矩阵
    for (int i = 0; i < n; ++i) {
        double xi = x.at<float>(i);
        double* row = A.ptr<double>(i);
        for (int j = 0; j < m; ++j) {
            row[j] = pow(xi, j);
        }
    }

    // 使用SVD分解求解最小二乘问题
    cv::solve(A, y, coeffs, cv::DECOMP_SVD);

    // 翻转系数顺序以匹配[x³, x², x, 常数项]格式
    cv::flip(coeffs, coeffs, 0);
}
//拟合单段曲线
void MainWindow::fitSingleSegmentCurve(const vector<cv::Point>& pts, cv::Vec4f& temp_coeffs, int& best_degree) {
    if (pts.size() < 2) return; // 至少需要2个点进行拟合
    best_degree = 1; // 默认最低阶数
    float min_aic = INFINITY;  // 初始化为正无穷大
    cv::Vec4f best_coeffs = {0, 0, 0, 0};

    // 尝试1-3阶曲线拟合
    for (int degree = 1; degree <= 3; ++degree) {
        // 确保有足够的点进行拟合（阶数+1个点）
        if (pts.size() < degree + 1) continue;

        cv::Mat coeffs;
        cv::Mat x(pts.size(), 1, CV_32F);
        cv::Mat y(pts.size(), 1, CV_32F);
        for (size_t i = 0; i < pts.size(); ++i) {
            x.at<float>(i) = pts[i].x;
            y.at<float>(i) = pts[i].y;
        }

        // 执行多项式拟合
        polyfit(x, y, degree, coeffs);

        // 计算当前阶数的拟合误差
        float current_error = 0;
        cv::Vec4f current_coeffs = {0, 0, 0, 0};
        // 系数填充 - 从后往前对齐，确保常数项在最后一位
        int start_index = 4 - coeffs.rows; // 计算起始索引
        for (int i = 0; i < coeffs.rows; ++i) {
            current_coeffs[start_index + i] = coeffs.at<double>(i); // 系数对齐
        }

        // 计算误差和
        for (size_t i = 0; i < pts.size(); ++i) {
            float x_val = pts[i].x;
            float y_val;
            // 根据当前拟合阶数计算多项式值
            switch(degree) {
            case 1: {// 一阶直线: ay = bx + c → y = (b/a)x + (c/a)
                // 使用后三个系数[a, b, c]，其中a=current_coeffs[1], b=current_coeffs[2], c=current_coeffs[3]
                float a = current_coeffs[1];
                float b = current_coeffs[2];
                float c = current_coeffs[3];
                y_val = (b * x_val + c) / a; // 求解y
                break;}
            case 2: // 二次曲线: y = ax² + bx + c (a=current_coeffs[1], b=current_coeffs[2], c=current_coeffs[3])
                y_val = current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
                break;
            case 3: // 三次曲线: y = ax³ + bx² + cx + d
                y_val = current_coeffs[0] * x_val*x_val*x_val + current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
                break;
            default: // 默认为线性
                y_val = current_coeffs[0] * x_val*x_val*x_val + current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
            }
            current_error += abs(y_val - pts[i].y);
        }

        // 使用AIC准则选择最优模型（平衡拟合优度和复杂度）
        float aic = 2*degree + 2*log(current_error);
        if (aic < min_aic || (abs(aic - min_aic) < 1e-6 && degree < best_degree)) {
            min_aic = aic;  // 存储最小AIC值而非误差
            best_degree = degree;
            best_coeffs = current_coeffs;
        }
    }

    temp_coeffs = best_coeffs;

}
//拟合全局焊缝曲线
vector<MainWindow::Line> MainWindow::fitGlobalWeldCurve(vector<cv::Point>& D, vector<vector<cv::Point>>& D_vec) {
    float t = 3.0;
    // 定义内点阈值 t
    int Nf = 200, min_point = 5;
    // 定义迭代次数 Nf 和最小点数 min_point(拟合直线所需的最小点数)
    if (D.size() < 4) return {};
    vector<MainWindow::Line> lines;
    vector<int> x_min;
    vector<int> corners = detectCornerPoints(D);
    LOGDEBUG << "角点索引顺序:" << corners;
    for (auto idx : corners) {
        LOGDEBUG << "x坐标:" << D[idx].x;
    }
    int prev = 0;
    vector<vector<cv::Point>> CurvePoints;
    // 处理每个角点之间的线段
    for (size_t i = 0; i < corners.size()+1; ++i) {
        int curr = corners[i];
        if (curr > prev) {
            vector<cv::Point> segment(D.begin() + prev, D.begin() + curr + 1);
            CurvePoints.push_back(segment);
        }
        prev = curr;
    }
    int index = 0;
    while (D.size() >= min_point && index < corners.size()+1) {
        LOGDEBUG << D.size();
        vector<Point> D_; // 定义一个向量 D_，用于存储当前拟合直线的内点
        vector<Point> D_next; // 定义一个向量 D_next，用于存储下一次迭代的点集
        MainWindow::Line line_best;
        int degree = 1;
        cv::Vec4f coeffs = {0, 0, 0, 0};

        for (int inter = 0; inter < Nf; ++inter) {
            MainWindow::Line line_temp; // 定义一个 Line 结构体变量 line_temp，用于存储当前迭代线
            // 对这一分段进行拟合
            fitSingleSegmentCurve(CurvePoints[index], coeffs, degree);
            line_temp.curve_degree = degree;
            switch(degree){
            case 1:
                line_temp.a = coeffs[1];
                line_temp.b = coeffs[2];
                line_temp.c = coeffs[3];
                line_temp.d = 0;
                line_temp.is_curve = false;
                break;
            case 2:
                line_temp.a = coeffs[1];
                line_temp.b = coeffs[2];
                line_temp.c = coeffs[3];
                line_temp.d = 0;
                line_temp.is_curve = true;
                break;
            case 3:
                line_temp.a = coeffs[0];
                line_temp.b = coeffs[1];
                line_temp.c = coeffs[2];
                line_temp.d = coeffs[3];
                line_temp.is_curve = true;
                break;
            }
            if(update_D_(CurvePoints[index], D_, D_next, line_temp, t)){
                line_best.a = line_temp.a;
                line_best.b = line_temp.b;
                line_best.c = line_temp.c;
                line_best.d = line_temp.d;
                line_best.is_curve = line_temp.is_curve;
                line_best.curve_degree = line_temp.curve_degree;
            }
        }
        // 按x轴坐标从小到大排序点序列
        std::sort(D_.begin(), D_.end(), [](const cv::Point& a, const cv::Point& b) {
            return a.x < b.x;
        });
        D_vec.emplace_back(D_);
        lines.emplace_back(line_best);
        ++index;
    }
    return lines;
}

void MainWindow::on_pb_FROSAC_2_clicked()
{
    m_img2InitialOrder.clear();
    // 定义图片目录路径
    fs::path imageDir = (sourceFileDir+"/img").toStdString();
    if (!fs::exists(imageDir) || !fs::is_directory(imageDir)) {
        cerr << "指定的图片目录不存在!" << endl;
        return;
    }

    // 清空保存目录下的所有图片
    QDir dir(sourceFileDir+"/img2");
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        foreach(QString file, files) {
            dir.remove(file);
        }
        LOGDEBUG << "Cleared all images in img2 directory";
    }

    QDir preprocessDir(sourceFileDir+"/preprocess_img");
    if (preprocessDir.exists()) {
        // 获取所有子目录（排除.和..）
        QStringList subDirs = preprocessDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        foreach (QString subDirName, subDirs) {
            QDir subDir(preprocessDir.filePath(subDirName));
            // 递归删除子目录及其所有内容
            if (subDir.removeRecursively()) {
                LOGDEBUG << "Deleted subdirectory: " << subDirName;
            } else {
                LOGDEBUG << "Failed to delete subdirectory: " << subDirName;
            }
        }
        LOGDEBUG << "Cleared all subdirectories in preprocess_img directory";
    }

    nlohmann::json_abi_v3_12_0::json outputJson;
    outputJson["pose"] = nlohmann::json_abi_v3_12_0::json::array();
    //vector<vector<double>> poses; // 定义用于存储位姿信息的变量

    // 遍历目录中的所有图片
    for (const auto& entry : fs::directory_iterator(imageDir)) {
        if (entry.is_regular_file() && (entry.path().extension() == ".png" || entry.path().extension() == ".jpg" || entry.path().extension() == ".jpeg")) {
            // 读取图像
            Mat original = imread(entry.path().string(), IMREAD_COLOR);
            if (original.empty()) {
                cerr << "无法加载图像: " << entry.path().string() << endl;
                continue;
            }
            std::string imagePath = entry.path().string();
            // 提取文件名中的位姿信息
            QString fileName = QString::fromStdWString(entry.path().stem().wstring());
            LOGDEBUG <<"文件名：" <<fileName;
            QStringList poseList = fileName.split(',');
            cv::Point2f lt, rt, lb, rb;
            bool validpose = false;
            bool validjson = false;
            vector<double> currentpose;
            vector<vector<Point>> D_vec;
            vector<cv::Point> D = frosac_preprocess(original, fileName);
            // 使用全局拟合函数(已集成策略切换)
            vector<Line> lines = fitGlobalWeldCurve(D, D_vec);
            int lineCount = lines.size();
            if(lineCount > 11){
                continue;
            }

            auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };
            //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
            //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
            if(lines.size()>=4){
                // lt = 第一条和第二条曲线交点
                lt = computeIntersection(lines[0], lines[1]);
                // rt = 倒数第二条和最后一条曲线交点

                rt = computeIntersection(lines[lineCount-2], lines[lineCount-1]);
                // rb = 倒数第二条曲线起点（已按x排序，取第一个点）
                rb = static_cast<cv::Point2f>(D_vec[lineCount-2].front());
                // lb = 第二条曲线终点（已按x排序，取最后一个点）
                lb = static_cast<cv::Point2f>(D_vec[1].back());
            } else if(lines.size()==3){
                if(ui->cb_Ll->isChecked() || ui->cb_Lr->isChecked()){
                    cv::Point2f L = D_vec[0].back();
                    cv::Point2f R = D_vec[2].front();
                    if(L.y > R.y){
                        lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[2][0+D_vec[1].size()];
                        rb = lb;
                    }
                }else{
                    cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                    lt = computeIntersection(lines[0], lines[1]);
                    //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                    lb = static_cast<cv::Point2f>(D_vec[1].back());
                    rt = static_cast<cv::Point2f>(D_vec[2].front());
                    //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                    rb = lb;
                }
            }else if(lines.size()==2){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[1].front();
                if(L.y>R.y){
                    lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[1][0+int(cv::norm(L-R))];
                    rb = lb;
                }
            }
            if (!(1280>lb.x && 1024 > lb.y && 1280 >rb.x  && 1024 >rb.y &&lb.x > 0 && lb.y > 0 && rb.x > 0 && rb.y > 0)){
                continue;
            }




            LOGDEBUG<<"图片位姿"<<poseList;
            double x = poseList[0].toDouble();
            double y = poseList[1].toDouble();
            double z = poseList[2].toDouble();
            double Rx = poseList[3].toDouble();
            double Ry = poseList[4].toDouble();
            double Rz = poseList[5].toDouble();
            QVector3D base_coord(x * 1000, y * 1000, z * 1000);
            //currentpose = {x, y, z, Rx, Ry, Rz};

            nlohmann::json currentPoseGroup = nlohmann::json::array();

            auto isValidPoint = [&](const cv::Point2f& pt){
                return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
            };

            // 转换并存储四个点 =======================
            auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
                if (isValidPoint(pt)) {
                    // 转换像素坐标为空间坐标
                    QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                    // 解析结果并转换为米单位
                    QStringList coords = result.remove("(").remove(")").split(",");
                    if (coords.size() == 3) {
                        double x = coords[0].toDouble() / 1000.0;
                        double y = coords[1].toDouble() / 1000.0;
                        double z = coords[2].toDouble() / 1000.0;

                        // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                        nlohmann::json pointData = nlohmann::json::array();
                        pointData.push_back(x);
                        pointData.push_back(y);
                        pointData.push_back(z);
                        pointData.push_back(Rx);
                        pointData.push_back(Ry);
                        pointData.push_back(Rz);
                        pointData.push_back(label);

                        currentPoseGroup.push_back(pointData);
                    }
                }
            };

            // 转换四个点
            convertAndAddPoint(lt, "LT");
            convertAndAddPoint(rt, "RT");
            convertAndAddPoint(lb, "LB");
            convertAndAddPoint(rb, "RB");

            // 如果成功转换了所有四个点，添加到JSON
            if (currentPoseGroup.size() == 4) {
                auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
                {
                    if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                        return std::nullopt;

                    QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                    QStringList c = q.remove('(').remove(')').split(',');
                    if (c.size() != 3) return std::nullopt;

                    return cv::Point3d(c[0].toDouble() / 1000.0,
                                       c[1].toDouble() / 1000.0,
                                       c[2].toDouble() / 1000.0);
                };
                //第二部分写入的方法
                auto appendPose = [&](const cv::Point3d& p3, const std::string& label)
                {
                    nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                    currentPoseGroup.push_back(std::move(j));
                };
                //转换
                std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
                std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
                std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
                std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
                //保证和原来的代码一致，改个名
                cv::Point3d LT = *lt3;
                cv::Point3d RT = *rt3;
                cv::Point3d LB = *lb3;
                cv::Point3d RB = *rb3;
                //返回都有效的情况下进行放缩
                if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                    //计算两段各自长度，根据搭接类型进行调节
                    double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                    double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                    if (ui->cb_Ll->isChecked())
                    {
                        // 让 RT-RB 的距离 = LB-LT 的距离
                        double targetLen = LB2LT;
                        double curLen    = RB2RT;
                        if (curLen > 1e-6)          // 避免除零
                        {
                            double scale = targetLen / curLen;
                            RT = RB + (RT - RB) * scale;
                        }
                    }else if (ui->cb_Lr->isChecked())
                    {
                        double targetLen = RB2RT;
                        double curLen    = LB2LT;
                        if (curLen > 1e-6)
                        {
                            double scale = targetLen / curLen;
                            LT = LB + (LT - LB) * scale;
                        }
                    }
                }
                //插入到局部文本
                appendPose(LT, "LT");
                appendPose(RT, "RT");
                appendPose(LB, "LB");
                appendPose(RB, "RB");
                outputJson["pose"].push_back(currentPoseGroup);
                drawGlobalWeldCurve(original, imagePath, lt, rt, lb, rb, D_vec, lines);

            }

        }
    }

    QFile jsonFile(m_jsonFilePath);
    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        jsonFile.resize(0); // 显式清空文件内容
        QTextStream out(&jsonFile);
        out << QString::fromStdString(outputJson.dump(4)) << endl;
        jsonFile.close();
        LOGDEBUG << "轨迹文件已保存：" <<  m_jsonFilePath;
        LOGDEBUG << "写入 JSON 数据结构: " << outputJson["pose"].size() << " 组位姿数据";
    } else {
        LOGDEBUG << "无法打开轨迹文件：" << m_jsonFilePath;
    }

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "/img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 设置文件过滤规则（仅文件、非符号链接、可读）
    img2Dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::Readable);

    // 4. 图像格式过滤
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp" << "*.gif" << "*.tiff" << "*.svg";
    img2Dir.setNameFilters(filters);

    // 5. 获取文件列表（按名称）
    foreach (const QString& fileName, img2Dir.entryList(filters, img2Dir.filter(), QDir::Name)) {
        m_img2InitialOrder.append(img2Dir.filePath(fileName)); // 转换为绝对路径
    }
    img2ImageList = m_img2InitialOrder;
}
//绘制全局焊缝曲线
void MainWindow::drawGlobalWeldCurve(const cv::Mat& image, const std::string& originalImagePath,
                                     cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb,
                                     const vector<vector<cv::Point>>& D_vec, const vector<Line>& lines) {
    // 创建原图的副本用于绘制
    cv::Mat copiedImage = image.clone();

    // 提取原图文件名
    fs::path originalPath(originalImagePath);
    std::string fileName = originalPath.filename().string();

    // 目标文件夹路径（与drawLines保持一致）
    fs::path targetDir((sourceFileDir+"/img2").toStdString());
    if (!fs::exists(targetDir)) {
        fs::create_directories(targetDir);
    }

    // 绘制全局拟合曲线（红线，线宽2），基于曲线方程和D_vec范围
    if (!D_vec.empty() && !lines.empty()) {
        for (size_t curveIdx = 0; curveIdx < D_vec.size(); ++curveIdx) {
            if (D_vec[curveIdx].empty() || curveIdx >= lines.size()) continue;

            // 获取当前曲线的参数和范围
            const Line& line = lines[curveIdx];
            float minX = D_vec[curveIdx].front().x;
            float maxX = D_vec[curveIdx].back().x;
            if (minX > maxX) std::swap(minX, maxX);

            // 根据曲线类型计算y值（使用lines中的曲线方程）
            auto calculateY = [&](float x) -> float {
                // 添加数值稳定性检查（参照drawLines函数的参数退化处理）
                switch(line.curve_degree) {
                case 1: // 直线 ay = bx + c
                    // 检查参数退化情况
                    if (std::abs(line.a) < 1e-5) { // a接近0，水平线退化
                        return (-line.c) / line.b; // y = -c/b
                    } else if (std::abs(line.b) < 1e-5) { // b接近0，垂直线退化
                        return 0; // 垂直直线不适合此曲线类型，返回0
                    }
                    return (line.b * x + line.c)/line.a;
                case 2: // 二次曲线 y = ax² + bx + c
                    // 检查二次项系数是否接近0（退化为一次曲线）
                    if (std::abs(line.a) < 1e-5) {
                        // 退化为一次曲线 y = bx + c
                        return line.b * x + line.c;
                    }
                    return line.a * x * x + line.b * x + line.c;
                case 3: // 三次曲线 y = ax³ + bx² + cx + d
                    // 检查高次项系数是否接近0（退化情况）
                    if (std::abs(line.a) < 1e-5) {
                        // 退化为二次曲线 y = bx² + cx + d
                        if (std::abs(line.b) < 1e-5) {
                            // 进一步退化为一次曲线 y = cx + d
                            return line.c * x + line.d;
                        }
                        return line.b * x * x + line.c * x + line.d;
                    }
                    return line.a * x * x * x + line.b * x * x + line.c * x + line.d;
                default: return 0.0f;
                }
            };

            // 根据曲线方程生成点（20个采样点确保平滑）
            vector<Point> curvePoints;
            int sampleCount = 20;
            float step = (maxX - minX) / sampleCount;

            for (int i = 0; i <= sampleCount; ++i) {
                float x = minX + i * step;
                float y = calculateY(x);

                // 添加边界检查（确保点在图像范围内）
                if (x >= 0 && x < image.cols && y >= 0 && y < image.rows) {
                    curvePoints.emplace_back(cvRound(x), cvRound(y));
                }
            }

            // 绘制该曲线段
            if (curvePoints.size() > 1) {
                cv::polylines(copiedImage, curvePoints, false, cv::Scalar(0, 0, 255), 2);
            }
        }
    }
    auto isValidPoint = [&](const cv::Point2f& pt) {
        return pt.x >= 0 && pt.y >= 0 && pt.x < 1280 && pt.y < 1024;
    };

    // 绘制四个关键点（仅在有效时绘制）
    if (isValidPoint(lt)) {
        cv::circle(copiedImage, cv::Point(lt.x, lt.y), 6, cv::Scalar(0, 255, 255), -1);  // 黄色 - lt
        cv::putText(copiedImage, "lt", cv::Point(lt.x + 10, lt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 255), 2);
    }

    if (isValidPoint(rt)) {
        cv::circle(copiedImage, cv::Point(rt.x, rt.y), 6, cv::Scalar(0, 255, 0), -1);    // 绿色 - rt
        cv::putText(copiedImage, "rt", cv::Point(rt.x + 10, rt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 0), 2);
    }

    if (isValidPoint(lb)) {
        cv::circle(copiedImage, cv::Point(lb.x, lb.y), 6, cv::Scalar(255, 0, 0), -1);    // 蓝色 - lb
        cv::putText(copiedImage, "lb", cv::Point(lb.x + 10, lb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 0), 2);
    }

    if (isValidPoint(rb)) {
        cv::circle(copiedImage, cv::Point(rb.x, rb.y), 6, cv::Scalar(255, 0, 255), -1);  // 紫色 - rb
        cv::putText(copiedImage, "rb", cv::Point(rb.x + 10, rb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 255), 2);
    }

    // 保存绘制后的图像
    cv::imwrite((targetDir / fileName).string(), copiedImage);
}
//生成角度图表
void MainWindow::generateAngleChart(const std::vector<float>& angleChanges, const QString& saveDir, const QString& fileName)
{
    if (angleChanges.empty()) {
        LOGDEBUG << "角度数据为空，无法生成统计图";
        return;
    }

    // 创建保存目录
    QDir dir;
    if (!dir.exists(saveDir) && !dir.mkpath(saveDir)) {
        LOGDEBUG << "无法创建目录: " << saveDir;
        return;
    }

    // 图像绘制参数
    int width = 1200;  // 图像宽度
    int height = 600;  // 图像高度
    int margin = 50;   // 边距
    cv::Mat chart(height, width, CV_8UC3, cv::Scalar(255, 255, 255));

    // 绘制坐标轴
    cv::line(chart, cv::Point(margin, margin), cv::Point(margin, height - margin), cv::Scalar(0, 0, 0), 2);
    cv::line(chart, cv::Point(margin, height - margin), cv::Point(width - margin, height - margin), cv::Scalar(0, 0, 0), 2);

    // 计算数据范围
    float maxAngle = *max_element(angleChanges.begin(), angleChanges.end());
    float minAngle = *min_element(angleChanges.begin(), angleChanges.end());
    float range = maxAngle - minAngle;
    if (range < 1e-6) range = 1e-6;  // 避免除零

    // 绘制数据点和连接线
    cv::Scalar lineColor(0, 0, 255);  // 红色线条
    cv::Scalar pointColor(255, 0, 0); // 蓝色点
    int pointRadius = 3;
    int prevX = -1, prevY = -1;

    for (size_t idx = 0; idx < angleChanges.size(); ++idx) {
        // 数据坐标映射到图像坐标
        int x = margin + (width - 2*margin) * idx / (angleChanges.size() - 1);
        int y = height - margin - (height - 2*margin) * (angleChanges[idx] - minAngle) / range;

        // 绘制连接线
        if (prevX != -1 && prevY != -1) {
            cv::line(chart, cv::Point(prevX, prevY), cv::Point(x, y), lineColor, 1);
        }

        // 绘制数据点
        cv::circle(chart, cv::Point(x, y), pointRadius, pointColor, -1);

        prevX = x;
        prevY = y;
    }

    // 添加标题和标签
    cv::putText(chart, "角度变化统计", cv::Point(width/2 - 80, margin/2 + 10),
                cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 0), 2);
    cv::putText(chart, "索引(i)", cv::Point(width/2 - 30, height - margin/2 + 15),
                cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 0), 1);
    cv::putText(chart, "角度(弧度)", cv::Point(margin/2 - 40, height/2 + 10),
                cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 0), 1, 0, true);

    // 保存图像
    QString savePath = QString("%1/%2").arg(saveDir).arg(fileName);
    cv::imwrite(savePath.toStdString(), chart);
    LOGDEBUG << "角度变化统计图已保存至: " << savePath;
}





/***
 * 三、直缝、环缝各自的识别执行函数(综合以上所有方法)*
 ***/
void MainWindow::straightImage()
{
    QPixmap pixmap = *ui->Imglabel->pixmap();
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (!pixmap.isNull() && ret == 0)
    {
        qint64 captureTimestamp = QDateTime::currentMSecsSinceEpoch();
        // 调整图像大小
        QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        // 获取当前位姿（单位：米）
        float x_base = current_state.pose.position.x;
        float y_base = current_state.pose.position.y;
        float z_base = current_state.pose.position.z;
        float Rx = current_state.pose.euler.rx;
        float Ry = current_state.pose.euler.ry;
        float Rz = current_state.pose.euler.rz;

        // 用于空间坐标转换的基准坐标（毫米单位）
        QVector3D base_coord(x_base * 1000, y_base * 1000, z_base * 1000);
        QString pose = QString("%1,%2,%3,%4,%5,%6,").arg(x_base,0,'f',7).arg(y_base,0,'f',7).arg(z_base,0,'f',7).arg(Rx,0,'f',7).arg(Ry,0,'f',7).arg(Rz,0,'f',7);

        // 转换为OpenCV图像
        QImage image = resizedPixmap.toImage();

        // 创建一个存储BGR格式的Mat
        cv::Mat converted;

        // 检查图像格式并进行相应转换
        if (image.format() == QImage::Format_ARGB32) {
            // 4通道图像转换为3通道BGR
            cv::Mat rgbaMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbaMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB32 ||
                   image.format() == QImage::Format_ARGB32_Premultiplied) {
            // 32位格式(ARGB)转换为3通道BGR
            cv::Mat argbMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(argbMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB888) {
            // 24位RGB格式转换为3通道BGR
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            // 注意：QImage的RGB888格式是RGB顺序，而OpenCV默认是BGR顺序
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        } else if (image.format() == QImage::Format_Grayscale8) {
            // 单通道灰度图转换为3通道BGR
            cv::Mat grayMat(image.height(), image.width(), CV_8UC1, image.bits(), image.bytesPerLine());
            cv::cvtColor(grayMat, converted, cv::COLOR_GRAY2BGR);
        } else {
            // 其他格式先转换为RGB888，再转换为BGR
            image = image.convertToFormat(QImage::Format_RGB888);
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        }

        // 确保深拷贝数据以确保内存安全
        converted = converted.clone();

        // 执行预处理和 FROSAC 算法
        vector<vector<Point>> D_vec;
        vector<cv::Point> D = frosac_preprocess(converted, pose);
        if(ui->cb_V->isChecked()) {D = compressPoints(D);}
        vector<Line> lines = FROSAC(D, D_vec);
        if(lines.size() < 2) {
            LOGDEBUG << tr("No Enough Lines") << tr("未检测到足够的直线来计算交点。");
            return;
        }else if(lines.size() >= 5 ){
            LOGDEBUG << tr("Too Much Lines") << tr("交叉线太多。");
            return;
        }

        cv::Point2f lt, rt, lb, rb, midPoint;
        auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

        //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
        //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
        if(lines.size()==4){
            double a2=0.0 , a3=0.0;
            for(const auto &point:D_vec[2]){
                a2 += point.x;
            }
            for(const auto &point:D_vec[3]){
                a3 += point.x;
            }
            a2 /= D_vec[2].size();
            a3 /= D_vec[2].size();
            if(a2>a3){
                std::swap(lines[2],lines[3]);
                std::swap(D_vec[2],D_vec[3]);
            }
            lt = computeIntersection(lines[0], lines[1]);
            rt = computeIntersection(lines[0], lines[3]);
            auto minIt = std::min_element(D_vec[3].begin(), D_vec[3].end(), compareX);
            rb = static_cast<cv::Point2f>(*minIt); // 解引用迭代器并转换类型
            auto maxIt = std::max_element(D_vec[1].begin(), D_vec[1].end(), compareX);
            lb = static_cast<cv::Point2f>(*maxIt); // 解引用迭代器并转换类型
        }else if(lines.size()==3){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
            if(ui->cb_Ll->isChecked()||ui->cb_Lr->isChecked()){
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[2].front();
                if(L.y > R.y){
                    lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[2][0+D_vec[1].size()];
                    rb = lb;
                }
            }else{

                cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                lt = computeIntersection(lines[0], lines[1]);
                //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                lb = inter;
                //lb = D_vec[1].back();
                rt = computeIntersection(lines[2], lines[0]);
                //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                rb = lb;
            }
        }else if(lines.size()==2){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            cv::Point2f L = D_vec[0].back();
            cv::Point2f R = D_vec[1].front();
            if(abs(L.x-R.x) >= 100){
                return;
            }else{
                if(L.y>R.y){
                    lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[1][0+int(cv::norm(L-R))];
                    rb = lb;
                }
            }
        }

        nlohmann::json currentPoseGroup = nlohmann::json::array();

        auto isValidPoint = [&](const cv::Point2f& pt){
            return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
        };

        // 转换并存储四个点 =======================
        auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
            if (isValidPoint(pt)) {
                // 转换像素坐标为空间坐标
                QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);


                // 解析结果并转换为米单位
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble() / 1000.0;
                    double y = coords[1].toDouble() / 1000.0;
                    double z = coords[2].toDouble() / 1000.0;

                    // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                    nlohmann::json pointData = nlohmann::json::array();
                    pointData.push_back(x);
                    pointData.push_back(y);
                    pointData.push_back(z);
                    pointData.push_back(Rx);
                    pointData.push_back(Ry);
                    pointData.push_back(Rz);
                    pointData.push_back(label);

                    currentPoseGroup.push_back(pointData);
                }else{
                    LOGDEBUG << tr("pt2World Transform Failed") ;
                }
            }else{
                LOGDEBUG << tr("pt Wrong:") ;
            }
        };

        // 转换四个点
        convertAndAddPoint(lt, "LT");
        convertAndAddPoint(rt, "RT");
        convertAndAddPoint(lb, "LB");
        convertAndAddPoint(rb, "RB");

        // 如果成功转换了所有四个点，添加到JSON
        if (currentPoseGroup.size() == 4) {
            auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
            {
                if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                    return std::nullopt;

                QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                QStringList c = q.remove('(').remove(')').split(',');
                if (c.size() != 3) return std::nullopt;

                return cv::Point3d(c[0].toDouble() / 1000.0,
                                   c[1].toDouble() / 1000.0,
                                   c[2].toDouble() / 1000.0);
            };
            //第二部分写入的方法
            auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                // 检查是否存在相同label的元素
                for (auto& item : currentPoseGroup) {
                    // 假设label存储在json对象的最后一个元素
                    if (item.size() > 0 && item.back() == label) {
                        item = j;  // 覆盖原数据
                        break;
                    }
                }
            };
            //转换
            std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
            std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
            std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
            std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
            //保证和原来的代码一致，改个名
            cv::Point3d LT = *lt3;
            cv::Point3d RT = *rt3;
            cv::Point3d LB = *lb3;
            cv::Point3d RB = *rb3;
            //返回都有效的情况下进行放缩
            if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                //计算两段各自长度，根据搭接类型进行调节
                double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                if (ui->cb_Ll->isChecked())
                {
                    // 让 RT-RB 的距离 = LB-LT 的距离
                    double targetLen = LB2LT;
                    double curLen    = RB2RT;
                    if (curLen > 1e-6)          // 避免除零
                    {
                        double scale = targetLen / curLen;
                        RT = RB + (RT - RB) * scale;
                    }
                }else if (ui->cb_Lr->isChecked())
                {
                    double targetLen = RB2RT;
                    double curLen    = LB2LT;
                    if (curLen > 1e-6)
                    {
                        double scale = targetLen / curLen;
                        LT = LB + (LT - LB) * scale;
                    }
                }
            }
            //插入到局部文本
            appendPose(LT, "LT");
            appendPose(RT, "RT");
            appendPose(LB, "LB");
            appendPose(RB, "RB");

            m_outputJson["pose"].push_back(currentPoseGroup);
            LOGDEBUG << "pose 4d added";
            // 构造保存路径
            QString filePath = QString(sourceFileDir+"/img\\%1.png").arg(pose);
            // 保存图像
            if (!resizedPixmap.save(filePath)){
                LOGDEBUG << tr("Save Failed") << tr("Failed to save the image.");
                return;
            }
            else{
                LOGDEBUG << QString("Image saved successfully to %1").arg(filePath);
            }
            drawLines(converted, lines, filePath.toUtf8().toStdString(), lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);

            // 实时控制：计算并发送中点(基于lb rb 像素中点转换)
            if (isValidPoint(lb) && isValidPoint(rb)) {
                cv::Point2f midPoint((lb.x + rb.x)/2, (lb.y + rb.y)/2);
                QString result = ptworld->pt2World(midPoint.x, midPoint.y, base_coord, Rx, Ry, Rz);
                QStringList coords = result.remove("(").remove(")").split(",");
                rm_pose_t current;
                current.position.x = coords[0].toDouble()/1000.0;
                current.position.y = coords[1].toDouble()/1000.0;
                current.position.z = coords[2].toDouble()/1000.0;
                current.euler.rx = Rx;
                current.euler.ry = Ry;
                current.euler.rz = Rz;

                emit sendBotDataToClient(current);
                LOGDEBUG << QString("跟踪获取耗时：%1ms").arg(QDateTime::currentMSecsSinceEpoch() - captureTimestamp);
            }
        }
    }else{
        LOGDEBUG << QString("没有图片或机械臂求解错误:%1").arg(ret);
        return;
    }
}

void MainWindow::roundImage()
{
    // 获取 QLabel 上的 QPixmap
    QPixmap pixmap = *ui->Imglabel->pixmap();
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (!pixmap.isNull() && ret == 0)
    {
        qint64 captureTimestamp = QDateTime::currentMSecsSinceEpoch();
        // 调整图像大小为 1280x1024
        QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        // 获取当前机械臂位姿作为图片名
        float x_base = current_state.pose.position.x;
        float y_base = current_state.pose.position.y;
        float z_base = current_state.pose.position.z;
        float Rx = current_state.pose.euler.rx;
        float Ry = current_state.pose.euler.ry;
        float Rz = current_state.pose.euler.rz;
        // 用于空间坐标转换的基准坐标（毫米单位）
        QVector3D base_coord(x_base * 1000, y_base * 1000, z_base * 1000);
        QString pose = QString("%1,%2,%3,%4,%5,%6,").arg(x_base,0,'f',7).arg(y_base,0,'f',7).arg(z_base,0,'f',7).arg(Rx,0,'f',7).arg(Ry,0,'f',7).arg(Rz,0,'f',7);

        // 转换为OpenCV图像
        QImage image = resizedPixmap.toImage();

        // 创建一个存储BGR格式的Mat
        cv::Mat converted;

        // 检查图像格式并进行相应转换
        if (image.format() == QImage::Format_ARGB32) {
            // 4通道图像转换为3通道BGR
            cv::Mat rgbaMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbaMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB32 ||
                   image.format() == QImage::Format_ARGB32_Premultiplied) {
            // 32位格式(ARGB)转换为3通道BGR
            cv::Mat argbMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(argbMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB888) {
            // 24位RGB格式转换为3通道BGR
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            // 注意：QImage的RGB888格式是RGB顺序，而OpenCV默认是BGR顺序
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        } else if (image.format() == QImage::Format_Grayscale8) {
            // 单通道灰度图转换为3通道BGR
            cv::Mat grayMat(image.height(), image.width(), CV_8UC1, image.bits(), image.bytesPerLine());
            cv::cvtColor(grayMat, converted, cv::COLOR_GRAY2BGR);
        } else {
            // 其他格式先转换为RGB888，再转换为BGR
            image = image.convertToFormat(QImage::Format_RGB888);
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        }

        // 确保深拷贝数据以确保内存安全
        converted = converted.clone();

        // 执行预处理和 FROSAC 算法
        vector<vector<Point>> D_vec;
        vector<cv::Point> D = frosac_preprocess(converted, pose);
        vector<Line> lines = FROSAC(D, D_vec);
        if(lines.size() < 2) {
            LOGDEBUG << tr("No Enough Lines") << tr("未检测到足够的直线来计算交点。");
            return;
        }else if(lines.size() >= 4 ){
            LOGDEBUG << tr("Too Much Lines") << tr("交叉线太多。");
            return;
        }

        cv::Point2f lt, rt, lb, rb, midPoint;
        auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

        //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
        //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
        if(ui->cb_cap->isChecked())
        {
            int n = static_cast<int>(lines.size());

            if(n >= 2 && ui->cb_Ll->isChecked())
            {
                // 左搭接
                const auto& base = D_vec[n - 1];
                const auto& adj  = D_vec[n - 2];
                int adj_len = static_cast<int>(adj.size());

                // rb：抛弃前4个噪声点，取 index=4
                int rb_idx = std::min(4, static_cast<int>(base.size()) - 1);
                rb = static_cast<cv::Point2f>(base[rb_idx]);
                lb = static_cast<cv::Point2f>(adj.back());
                lt = static_cast<cv::Point2f>(adj.front());
                int rt_idx = std::min(rb_idx + adj_len,
                                      static_cast<int>(base.size()) - 1);
                rt = static_cast<cv::Point2f>(base[rt_idx]);

            }
            else if(n >= 2 && ui->cb_Lr->isChecked())
            {
                // 右搭接
                const auto& base = D_vec[0];
                const auto& adj  = D_vec[1];
                int adj_len = static_cast<int>(adj.size());
                lb = static_cast<cv::Point2f>(base.back());
                rb = static_cast<cv::Point2f>(adj.front());
                rt = static_cast<cv::Point2f>(adj.back());
                int lt_idx = std::max(0, static_cast<int>(base.size()) - 1 - adj_len);
                lt = static_cast<cv::Point2f>(base[lt_idx]);

            }
        }else if(lines.size()==3){

            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
            if(D_vec[0].size()>200 && D_vec[2].size()>300){
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[2].front();
                if(L.y > R.y){
                    lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[2][0+D_vec[1].size()];
                    rb = lb;
                }
            }else{
                cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                lt = computeIntersection(lines[0], lines[1]);
                //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                lb = inter;
                //lb = D_vec[1].back();
                rt = computeIntersection(lines[2], lines[0]);
                //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                rb = lb;
            }
        }else if(lines.size()==2){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            cv::Point2f L = D_vec[0].back();
            cv::Point2f R = D_vec[1].front();
            if(L.y>R.y){
                lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                lb = L;
                rt = R;
                rb = lb;
            }else{
                lt = L;
                lb = R;
                rt = D_vec[1][0+int(cv::norm(L-R))];
                rb = lb;
            }
        }

        nlohmann::json currentPoseGroup = nlohmann::json::array();

        auto isValidPoint = [&](const cv::Point2f& pt){
            return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
        };

        // 转换并存储四个点 =======================
        auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
            if (isValidPoint(pt)) {
                // 转换像素坐标为空间坐标
                QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                // 解析结果并转换为米单位
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble() / 1000.0;
                    double y = coords[1].toDouble() / 1000.0;
                    double z = coords[2].toDouble() / 1000.0;

                    // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                    nlohmann::json pointData = nlohmann::json::array();
                    pointData.push_back(x);
                    pointData.push_back(y);
                    pointData.push_back(z);
                    pointData.push_back(Rx);
                    pointData.push_back(Ry);
                    pointData.push_back(Rz);
                    pointData.push_back(label);

                    currentPoseGroup.push_back(pointData);
                }
            }
        };

        // 转换四个点
        convertAndAddPoint(lt, "LT");
        convertAndAddPoint(rt, "RT");
        convertAndAddPoint(lb, "LB");
        convertAndAddPoint(rb, "RB");

        // 如果成功转换了所有四个点，添加到JSON
        if (currentPoseGroup.size() == 4) {
            auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
            {
                if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                    return std::nullopt;

                QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                QStringList c = q.remove('(').remove(')').split(',');
                if (c.size() != 3) return std::nullopt;

                return cv::Point3d(c[0].toDouble() / 1000.0,
                                   c[1].toDouble() / 1000.0,
                                   c[2].toDouble() / 1000.0);
            };
            //第二部分写入的方法
            auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                // 检查是否存在相同label的元素
                for (auto& item : currentPoseGroup) {
                    // 假设label存储在json对象的最后一个元素
                    if (item.size() > 0 && item.back() == label) {
                        item = j;  // 覆盖原数据
                        break;
                    }
                }
            };
            //转换
            std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
            std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
            std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
            std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
            //保证和原来的代码一致，改个名
            cv::Point3d LT = *lt3;
            cv::Point3d RT = *rt3;
            cv::Point3d LB = *lb3;
            cv::Point3d RB = *rb3;
            //返回都有效的情况下进行放缩
            if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                //计算两段各自长度，根据搭接类型进行调节
                double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                if (ui->cb_Ll->isChecked())
                {
                    // 让 RT-RB 的距离 = LB-LT 的距离
                    double targetLen = LB2LT;
                    double curLen    = RB2RT;
                    if (curLen > 1e-6)          // 避免除零
                    {
                        double scale = targetLen / curLen;
                        RT = RB + (RT - RB) * scale;
                    }
                }else if (ui->cb_Lr->isChecked())
                {
                    double targetLen = RB2RT;
                    double curLen    = LB2LT;
                    if (curLen > 1e-6)
                    {
                        double scale = targetLen / curLen;
                        LT = LB + (LT - LB) * scale;
                    }
                }
            }
            //插入到局部文本
            appendPose(LT, "LT");
            appendPose(RT, "RT");
            appendPose(LB, "LB");
            appendPose(RB, "RB");

            // 计算相位差 - 识别点与机械臂底座在YZ平面内的角度差
            if (!(!lt3 || !rt3 || !lb3 || !rb3)) {
                // 选择一个有效的点（这里选择LB RB中点）
                cv::Point3d selectedPoint;
                selectedPoint.x = (LB.x + RB.x) / 2.0;
                selectedPoint.y = (LB.y + RB.y) / 2.0;
                selectedPoint.z = (LB.z + RB.z) / 2.0;

                // 获取机械臂底座中心点坐标（base_coord是从机械臂获取的当前位姿）
                double angleBase = accumulatedAngle + ServoStartangle;
                angleBase = fmodf(angleBase, 360.0f);
                if (angleBase < 0) {
                    angleBase += 360.0f;
                }
                double angleBaseRad = angleBase * M_PI / 180.0; // 转换为0-2π弧度

                // 计算两个向量与Y轴的夹角（弧度）
                double anglePoint = atan2(selectedPoint.z, selectedPoint.y); // 识别点连线与Y轴夹角

                // 优化的角度规约方法，确保角度在0-2π范围内
                anglePoint = fmod(anglePoint, 2 * M_PI); // 获取角度除以2π的余数
                if (anglePoint < 0) {
                    anglePoint += 2 * M_PI; // 如果余数为负，加上2π
                }

                // 计算基于劣弧的角度差
                // 先计算原始差值
                double phaseDiffRad = angleBaseRad - anglePoint;
                // 调整到-π到π范围（劣弧）
                if (phaseDiffRad > M_PI) {
                    phaseDiffRad -= 2 * M_PI;
                } else if (phaseDiffRad < -M_PI) {
                    phaseDiffRad += 2 * M_PI;
                }
                if (!firstFrameRecorded) {
                    firstFramePhaseDiff = phaseDiffRad;
                    firstFrameRecorded = true;
                    LOGDEBUG << "已记录第一帧相位差：" << firstFramePhaseDiff << "弧度";
                }

                // 将相位差添加到JSON中
                // 创建一个包含相位差的JSON对象
                nlohmann::json phaseDiffData = nlohmann::json::array();
                phaseDiffData.push_back(phaseDiffRad);
                phaseDiffData.push_back("phase_diff");
                currentPoseGroup.push_back(phaseDiffData);

                LOGDEBUG << QString("计算得到相位差: %1弧度").arg(phaseDiffRad);

                // 根据相位差计算焊枪区域并更新discWidget显示
                // 将相位差从弧度转换为角度
                double phaseDiffDeg = phaseDiffRad * 180.0 / M_PI;

                // 根据公式计算焊枪角度：discwidget = accumulatedangle + 90 - 相位差
                float torchAngle = angleBase - phaseDiffDeg;
                //float torchAngle = accumulatedAngle;
                torchAngle = fmodf(torchAngle, 360.0f);
                if (torchAngle < 0) {
                    torchAngle += 360.0f;
                }
                // 更新discWidget显示
                m_discWidget->updateRegionByAngle(torchAngle);
            }

            m_outputJson["pose"].push_back(currentPoseGroup);
            LOGDEBUG << "pose 4d added";
            emit imageRecognitionSucceeded();
            // 构造保存路径
            QString filePath = QString(sourceFileDir+"/img\\%1.png").arg(pose);
            // 保存图像
            if (!resizedPixmap.save(filePath)){
                LOGDEBUG << tr("Save Failed") << tr("Failed to save the image.");
                return;
            }
            else{
                LOGDEBUG << QString("Image saved successfully to %1").arg(filePath);
            }
            drawLines(converted, lines, filePath.toUtf8().toStdString(), lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);
            LOGDEBUG << QString("识别本帧耗时：%1ms").arg(QDateTime::currentMSecsSinceEpoch() - captureTimestamp);
        }
    }
    else{
        LOGDEBUG << tr("No Image") << tr("No image to save.");
    }
}



/***
 * 四、UI获取图像按钮、帧序列管理模块*
 ***/
//加载已有图像
void MainWindow::on_pb_loadpix_clicked()
{
    ui->btn_start_get_img->setText("打开摄像");
    if(laser_cameraThread!=nullptr){
        laser_cameraThread->stop_grab_img();
        laser_cameraThread->wait();
        delete laser_cameraThread;
        laser_cameraThread = nullptr;
    }
    getImage = false;

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString selectpath = sourceFileDir + "/img2";

    // 打开文件选择对话框，只显示图片文件
    QString filePath = QFileDialog::getOpenFileName(
        this,                  // 父窗口
        "选择图片文件",          // 对话框标题
        selectpath,   // 默认打开路径
        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif);;所有文件 (*)"
        );

    if (!filePath.isEmpty()) {
        // 用户选择了文件，处理文件路径
        LOGDEBUG << "选中的图片路径: " << filePath;
        ui->le_pixname->setText(filePath);
        updateImgList();
        // 加载图片并显示在Imglabel上
        QImage image(filePath);
        if (image.isNull()) {
            // 图片加载失败
            LOGDEBUG << "无法加载图片: " << filePath;
            QMessageBox::warning(this, "加载失败", "无法加载选中的图片文件，请检查文件格式是否正确。");
            return;
        }

        // 调整图片大小以适应Imglabel，保持纵横比
        QPixmap pixmap = QPixmap::fromImage(image.scaled(
            QSize(640, 512),
            Qt::IgnoreAspectRatio,    // 忽略纵横比
            Qt::SmoothTransformation // 平滑缩放
            ));

        // 在Imglabel上显示图片
        ui->Imglabel->setPixmap(pixmap);
        ui->Imglabel->setAlignment(Qt::AlignCenter); // 居中显示
    }
}

//删除已有焊缝图
void MainWindow::on_pb_deletpix_clicked()
{
    updateImgList();

    // 8. 定义JSON文件路径
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString jsonFilePath = sourceFileDir + "/GetWavePoint_exe\\converted_weld_data.json";
    QFile jsonFile(jsonFilePath);

    // 9. 打开JSON文件
    if (!jsonFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "文件错误", "无法打开JSON文件:\n" + jsonFile.errorString());
        return;
    }

    // 10. 解析JSON内容
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonFile.readAll(), &parseError);
    jsonFile.close();

    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::critical(this, "JSON解析错误", "解析失败:\n" + parseError.errorString());
        return;
    }

    // 11. 验证JSON结构（确保包含"pose"数组）
    if (!jsonDoc.isObject()) {
        QMessageBox::critical(this, "数据错误", "JSON根节点不是对象");
        return;
    }

    QJsonObject rootObj = jsonDoc.object();
    if (!rootObj.contains("pose") || !rootObj["pose"].isArray()) {
        QMessageBox::critical(this, "数据错误", "JSON中不存在有效的'pose'数组");
        return;
    }

    QJsonArray poseArray = rootObj["pose"].toArray();

    // 12. 检查索引有效性（imageIndex对应pose数组的二级对象）
    if (imageIndex >= poseArray.size()) {
        QMessageBox::critical(this, "索引错误", QString("imageIndex超出范围\n有效范围: 0~%1, 当前值: %2").arg(poseArray.size()-1).arg(imageIndex));
        return;
    }

    // 13. 删除对应二级对象（pose数组中的第imageIndex个元素）
    poseArray.removeAt(imageIndex);
    rootObj["pose"] = poseArray;
    jsonDoc.setObject(rootObj);

    // 14. 写回修改后的JSON文件
    if (!jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(this, "文件错误", "无法写入JSON文件:\n" + jsonFile.errorString());
        return;
    }
    jsonFile.resize(0);
    jsonFile.write(jsonDoc.toJson(QJsonDocument::Indented)); // 保留缩进格式
    jsonFile.close();

    // 删除对应的图片文件
    bool imageDeleted = false;
    if (QFile::exists(currentImagePath)) {
        imageDeleted = QFile::remove(currentImagePath);
        if (imageDeleted) {
            LOGDEBUG << "成功删除图片文件:" << currentImagePath;
        } else {
            LOGDEBUG << "删除图片文件失败:" << currentImagePath;
        }
    }

    // 15. 操作成功反馈
    QString message = QString("已删除JSON中第 %1 帧\n").arg(imageIndex);
    if (imageDeleted) {
        message += QString("并成功删除对应图像: %1").arg(QFileInfo(currentImagePath).fileName());
        img2ImageList.removeOne(currentImagePath);
    } else {
        message += QString("但删除图像失败: %1\n请检查文件权限或文件是否被占用").arg(QFileInfo(currentImagePath).fileName());
    }
    QMessageBox::information(this, "操作结果", message);
    ui->Imglabel->clear(); // 清除显示的图像

}

//更新帧序(以图像路径)
void MainWindow::updateImgList()
{
    currentImagePath = ui->le_pixname->text();
    // 1. 定义img2文件夹路径（使用项目相对路径）
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "/img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 基于初始顺序过滤当前存在的文件
    img2ImageList.clear();
    foreach (const QString& fileName, m_img2InitialOrder) {
        QString filePath = img2Dir.filePath(fileName);
        if (QFile::exists(filePath)) {
            img2ImageList.append(filePath);
        }
    }

    // 检查图像列表是否为空
    if (img2ImageList.isEmpty()) {
        QMessageBox::warning(this, "警告", "img2文件夹中未找到任何图像文件");
        return;
    }

    // 4. 计算当前图像在原始列表中的索引
    // 尝试精确匹配
    imageIndex = img2ImageList.indexOf(currentImagePath);

    // 如果精确匹配失败，尝试路径规范化后的匹配
    if (imageIndex == -1) {
        // 规范化当前图像路径
        QString normalizedPath = QDir::toNativeSeparators(currentImagePath);

        // 遍历img2ImageList进行模糊匹配
        for (int i = 0; i < img2ImageList.size(); i++) {
            QString listPath = QDir::toNativeSeparators(img2ImageList[i]);

            // 检查文件名是否相同（忽略路径部分）
            if (QFileInfo(normalizedPath).fileName() == QFileInfo(listPath).fileName()) {
                imageIndex = i;
                break;
            }
        }

        // 如果模糊匹配也失败，添加到列表
        if (imageIndex == -1) {
            // 添加当前图片路径到列表
            img2ImageList.append(currentImagePath);
            imageIndex = img2ImageList.size() - 1;

            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 警告：未在帧序列中找到当前图像，已自动添加到列表末尾，索引：" + QString::number(imageIndex));
        } else {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 提示：通过文件名匹配找到了当前图像，索引：" + QString::number(imageIndex));
        }
    }

    LOGDEBUG << "当前帧位次" << imageIndex;
    ui->le_ImgIndex->setText(QString::number(imageIndex));
}

//上一张图
void MainWindow::on_pb_prevpix_clicked()
{
    if (img2ImageList.isEmpty()) {
        updateImgList(); // 调用现有初始化函数
        if (img2ImageList.isEmpty()) {
            QMessageBox::warning(this, "提示", "没有找到图像文件");
            return;
        }
    }

    // 计算前一张索引（循环显示）
    imageIndex = (imageIndex - 1 + img2ImageList.size()) % img2ImageList.size();
    ui->le_ImgIndex->setText(QString::number(imageIndex));
    updateCurrentImage();
}

//下一张图
void MainWindow::on_pb_nextpix_clicked()
{
    if (img2ImageList.isEmpty()) {
        updateImgList(); // 调用现有初始化函数
        if (img2ImageList.isEmpty()) {
            QMessageBox::warning(this, "提示", "没有找到图像文件");
            return;
        }
    }

    // 计算后一张索引（循环显示）
    imageIndex = (imageIndex + 1 + img2ImageList.size()) % img2ImageList.size();
    ui->le_ImgIndex->setText(QString::number(imageIndex));
    updateCurrentImage();
}

//擦除当前帧识别结果
void MainWindow::on_pb_erase_clicked()
{
    // 获取当前显示的图片路径
    QString currentFilePath = ui->le_pixname->text();
    if (currentFilePath.isEmpty()) {
        QMessageBox::warning(this, "警告", "未加载任何图片");
        return;
    }

    // 提取文件名
    QFileInfo fileInfo(currentFilePath);
    QString fileName = fileInfo.fileName();

    // 构建原图路径(img文件夹)和目标路径(img2文件夹)
    // QString sourceFilePath = __FILE__;
    // QFileInfo srcFileInfo(sourceFilePath);
    // QString sourceFileDir = srcFileInfo.absolutePath();
    QString originalImagePath = sourceFileDir + "/img\\" + fileName;
    QString targetImagePath = sourceFileDir + "/img2\\" + fileName;

    // 检查原图是否存在
    if (!QFile::exists(originalImagePath)) {
        QMessageBox::critical(this, "错误", "原图不存在: " + originalImagePath);
        return;
    }

    // 删除目标文件(如果存在)并复制原图
    if (QFile::exists(targetImagePath)) {
        if (!QFile::remove(targetImagePath)) {
            QMessageBox::critical(this, "错误", "无法删除现有标记图片");
            return;
        }
    }

    if (QFile::copy(originalImagePath, targetImagePath)) {
        //QMessageBox::information(this, "成功", "标记已清除");
        updateImgList();
        // 重新加载并显示图片
        QImage image(targetImagePath);
        if (!image.isNull()) {
            QPixmap pixmap = QPixmap::fromImage(image.scaled(
                QSize(640, 512),
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation
                ));
            ui->Imglabel->setPixmap(pixmap);
            ui->Imglabel->setAlignment(Qt::AlignCenter);
        }
    } else {
        QMessageBox::critical(this, "错误", "无法复制原图到目标位置");
    }
}

//更新当前图像（图像前后帧切换核心函数）
void MainWindow::updateCurrentImage()
{
    if (imageIndex < 0 || imageIndex >= img2ImageList.size()) {
        QMessageBox::warning(this, "错误", "无效的图像索引");
        return;
    }

    // 更新当前图像路径
    currentImagePath = img2ImageList[imageIndex];
    ui->le_pixname->setText(currentImagePath);

    // 显示图像
    QPixmap pixmap(currentImagePath);
    if (pixmap.isNull()) {
        QMessageBox::warning(this, "错误", "无法加载图像: " + currentImagePath);
        return;
    }

    // 按比例缩放图像以适应标签
    ui->Imglabel->setPixmap(pixmap.scaled(
        QSize(640, 512),
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation
        ));
    ui->Imglabel->setAlignment(Qt::AlignCenter);
}

//末帧存图
void MainWindow::on_pb_savelastImg_clicked()
{
    // 获取当前显示的图片
    QPixmap pixmap = *ui->Imglabel->pixmap();
    if (pixmap.isNull()) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：没有可保存的图片");
        return;
    }

    // 获取机械臂当前位姿
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);
    if (ret != 0) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法获取机械臂位姿");
        return;
    }

    // 调整图像大小
    QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 获取当前位姿（单位：米）
    float x_base = current_state.pose.position.x;
    float y_base = current_state.pose.position.y;
    float z_base = current_state.pose.position.z;
    float Rx = current_state.pose.euler.rx;
    float Ry = current_state.pose.euler.ry;
    float Rz = current_state.pose.euler.rz;

    // 构造位姿字符串
    QString poseStr = QString("%1,%2,%3,%4,%5,%6").arg(x_base, 0, 'f', 7).arg(y_base, 0, 'f', 7).arg(z_base, 0, 'f', 7)
                          .arg(Rx, 0, 'f', 7).arg(Ry, 0, 'f', 7).arg(Rz, 0, 'f', 7);

    // 保存到img文件夹
    QString imgFolderPath = sourceFileDir+"/img";
    QDir imgDir(imgFolderPath);
    if (!imgDir.exists()) {
        imgDir.mkpath(".");
    }
    QString imgFilePath = imgFolderPath + "/" + poseStr + ".png";
    if (resizedPixmap.save(imgFilePath)) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功保存图片到：" + imgFilePath);
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：保存图片到img文件夹失败");
    }

    // 保存到img2文件夹
    QString img2FolderPath = sourceFileDir + "/img2";
    QDir img2Dir(img2FolderPath);
    if (!img2Dir.exists()) {
        img2Dir.mkpath(".");
    }
    QString img2FilePath = img2FolderPath + "/" + poseStr + ".png";
    if (resizedPixmap.save(img2FilePath)) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功保存图片到：" + img2FilePath);

        // 将图片路径添加到帧序列
        if (!img2ImageList.contains(img2FilePath)) {
            img2ImageList.append(img2FilePath);

            // 如果是第一次添加，同时更新初始顺序
            if (m_img2InitialOrder.isEmpty()) {
                m_img2InitialOrder = img2ImageList;
            }

            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功将图片添加到帧序列");
        }
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：保存图片到img2文件夹失败");
    }

    // 在JSON文件末尾补充全0帧
    QString jsonFilePath = sourceFileDir+"/GetWavePoint_exe/converted_weld_data.json";
    QFile jsonFile(jsonFilePath);
    if (jsonFile.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QTextStream stream(&jsonFile);
        QString jsonContent = stream.readAll();
        jsonFile.close();

        // 创建全0帧数据
        nlohmann::json zeroFrame = nlohmann::json::array();

        // 创建四个全0点
        for (const std::string& label : {"LT", "RT", "LB", "RB"}) {
            nlohmann::json zeroPoint = nlohmann::json::array();
            zeroPoint.push_back(0.0); // x
            zeroPoint.push_back(0.0); // y
            zeroPoint.push_back(0.0); // z
            zeroPoint.push_back(0.0); // Rx
            zeroPoint.push_back(0.0); // Ry
            zeroPoint.push_back(0.0); // Rz
            zeroPoint.push_back(label);
            zeroFrame.push_back(zeroPoint);
        }

        // 解析现有JSON
        nlohmann::json jsonData;
        try {
            jsonData = nlohmann::json::parse(jsonContent.toStdString());

            // 将全0帧添加到pose数组末尾
            jsonData["pose"].push_back(zeroFrame);

            // 写回文件
            if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream outStream(&jsonFile);
                outStream << QString::fromStdString(jsonData.dump(2));
                jsonFile.close();
                ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功在JSON文件末尾添加全0帧");
            } else {
                ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法写入JSON文件");
            }
        } catch (const nlohmann::json::exception& e) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：解析JSON文件失败：" + QString::fromStdString(e.what()));
        }
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法打开JSON文件");
    }
}

//手动改识别结果核心函数（LT/RT/LB/RB），配合事件过滤器使用
void MainWindow::updateCovertedPointInJSON()
{
    // 确定当前选中的角点类型
    QString targetLabel;
    if (ui->rb_lt->isChecked()) {
        targetLabel = "LT";
    } else if (ui->rb_rt->isChecked()) {
        targetLabel = "RT";
    } else if (ui->rb_lb->isChecked()) {
        targetLabel = "LB";
    } else if (ui->rb_rb->isChecked()) {
        targetLabel = "RB";
    } else {
        LOGDEBUG << "未选择任何角点类型";
        return;
    }
    QString curFilePath = ui->le_pixname->text();
    if (curFilePath.isEmpty()) {
        QMessageBox::warning(this, "警告", "未加载任何图片");
        return;
    }

    // 提取文件名
    QFileInfo fileInf(curFilePath);
    QString fileName = fileInf.fileName();
    LOGDEBUG <<"文件名：" <<fileName;
    QStringList poseList = fileName.split(',');
    double u = ui->X_edt->text().toDouble();
    double v = ui->Y_edt->text().toDouble();
    double x = poseList[0].toDouble();
    double y = poseList[1].toDouble();
    double z = poseList[2].toDouble();
    double Rx = poseList[3].toDouble();
    double Ry = poseList[4].toDouble();
    double Rz = poseList[5].toDouble();
    QVector3D base_coord(x * 1000, y * 1000, z * 1000);

    QString currentpose = ptworld->pt2World(u, v, base_coord, Rx, Ry, Rz);

    // 构造JSON文件路径
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString jsonFilePath = sourceFileDir + "/GetWavePoint_exe\\converted_weld_data.json";
    QFile jsonFile(jsonFilePath);

    // 打开并解析JSON文件
    if (!jsonFile.open(QIODevice::ReadWrite | QIODevice::Text)) {
        LOGDEBUG << "无法打开JSON文件: " << jsonFile.errorString();
        return;
    }

    QStringList coords = currentpose.remove("(").remove(")").split(",");
    if (coords.size() != 3) {
        LOGDEBUG << "坐标转换失败: " << currentpose;
        return;
    }

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonFile.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        LOGDEBUG << "JSON解析错误: " << parseError.errorString();
        jsonFile.close();
        return;
    }

    // 更新选中的角点信息
    QJsonObject rootObj = jsonDoc.object();
    if (rootObj.contains("pose") && rootObj["pose"].isArray()) {
        QJsonArray poseArray = rootObj["pose"].toArray();
        if (imageIndex >= 0 && imageIndex < poseArray.size()) {
            QJsonValue poseValue = poseArray[imageIndex];
            if (poseValue.isArray()) {
                QJsonArray pointArray = poseValue.toArray();
                for (int i = 0; i < pointArray.size(); ++i) {
                    QJsonArray pointData = pointArray[i].toArray();
                    if (pointData.size() == 7 && pointData[6].toString() == targetLabel) {
                        // 只更新前三位坐标，保留后三位姿态数据
                        pointData[0] = coords[0].toDouble() / 1000.0;
                        pointData[1] = coords[1].toDouble() / 1000.0;
                        pointData[2] = coords[2].toDouble() / 1000.0;
                        // 保留原有姿态数据 pointData[3], pointData[4], pointData[5]
                        pointArray[i] = pointData;
                        break;
                    }
                }
                poseArray[imageIndex] = pointArray;
                rootObj["pose"] = poseArray;
                jsonDoc.setObject(rootObj);

                // 写回JSON文件
                jsonFile.resize(0);
                jsonFile.write(jsonDoc.toJson());
                LOGDEBUG << QString("成功更新%1点信息到JSON文件").arg(targetLabel);
            }
        }
    }

    jsonFile.close();
    LOGDEBUG << "开始绘制标记，targetLabel=" << targetLabel;

    const QPixmap currentPixmap = *ui->Imglabel->pixmap();
    if (currentPixmap.isNull()) {
        // 处理没有图片的情况
        LOGDEBUG << "no picture!";
        return;
    }
    QPixmap pixmapCopy = currentPixmap.copy(); // 解引用并创建副本
    QPainter painter(&pixmapCopy);

    // 设置画笔和画刷（黄色标记）
    painter.setPen(QPen(Qt::yellow, 2));
    painter.setBrush(QBrush(Qt::yellow));

    // 绘制标记点（直径6像素的圆）
    int markerSize = 4;
    painter.drawEllipse(QPointF(u/2, v/2), markerSize/2, markerSize/2);

    // 绘制标签文本（黄色文字）
    painter.setPen(QPen(Qt::yellow)); // 将文字颜色改为黄色
    painter.setFont(QFont("Arial", 9, QFont::Normal));
    QRect textRect = painter.boundingRect(QRect(), Qt::AlignLeft, targetLabel);
    textRect.moveTo(u/2 + markerSize/2 + 10, v/2 - textRect.height()/2);
    // 移除黄色背景填充或根据需要调整背景色
    // painter.fillRect(textRect.adjusted(-2, -2, 2, 2), Qt::yellow);
    painter.drawText(textRect, Qt::AlignLeft, targetLabel);

    // 更新显示
    ui->Imglabel->setPixmap(pixmapCopy);
    ui->Imglabel->update(); // 强制刷新

    LOGDEBUG << "标记绘制完成";

}


