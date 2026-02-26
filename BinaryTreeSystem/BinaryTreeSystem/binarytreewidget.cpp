#include "binarytreewidget.h"
#include <QPainter>
#include <QFont>
#include <QDebug> // 调试用

// 构造函数：初始化根节点，设置控件背景
BinaryTreeWidget::BinaryTreeWidget(QWidget *parent)
    : QWidget(parent), root(nullptr)
{
    // 设置控件背景色，方便查看可视化区域
    setStyleSheet("background-color: white;");
    // 设置最小大小，避免被布局压缩
    setMinimumSize(600, 400);
}

// 设置根节点并触发重绘
void BinaryTreeWidget::setTreeRoot(IntTreeNode* root)
{
    this->root = root;
    qDebug() << "BinaryTreeWidget: 根节点更新，触发重绘"; // 调试日志
    update(); // 触发paintEvent，重新绘制树
}

// 绘制事件：入口函数，初始化画笔并开始递归绘制
void BinaryTreeWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event); // 忽略未使用的参数

    // 初始化画笔，开启抗锯齿（让绘制的线条/椭圆更平滑）
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 新增：如果控件宽度/高度为0，直接返回（避免无效绘制）
    if (width() <= 0 || height() <= 0) {
        qDebug() << "BinaryTreeWidget: 控件大小无效，跳过绘制";
        return;
    }

    if (root) {
        drawTree(painter, root, 0, 0, width());
    } else {
        // 空树时显示提示文字
        painter.setPen(Qt::gray);
        painter.drawText(rect(), Qt::AlignCenter, "二叉树为空，请构建或生成树");
    }
}

// 递归计算节点的绘制位置：返回节点的中心坐标（优化：限制坐标在控件内）
QPoint BinaryTreeWidget::calculateNodePos(IntTreeNode* node, int depth, int xStart, int xEnd)
{
    if (!node) {
        return QPoint(0, 0); // 空节点返回无效坐标
    }

    // x坐标：当前x范围的中间位置（保证树的对称）
    int x = (xStart + xEnd) / 2;
    // y坐标：深度 * 垂直间距 + 节点高度的一半（限制在控件内）
    int maxY = height() - NODE_HEIGHT / 2;
    int y = qMin(depth * VERTICAL_SPACE + NODE_HEIGHT / 2, maxY);

    // 限制x坐标在控件范围内（避免超出左右边界）
    x = qBound(NODE_WIDTH / 2, x, width() - NODE_WIDTH / 2);

    qDebug() << "节点值：" << node->data << " 坐标：(" << x << "," << y << ")"; // 调试日志
    return QPoint(x, y);
}

// 递归绘制树：先绘子树，再绘连线，最后绘节点
void BinaryTreeWidget::drawTree(QPainter& painter, IntTreeNode* node, int depth, int xStart, int xEnd)
{
    if (!node) {
        return; // 空节点，终止递归
    }

    // 1. 计算当前节点的中心坐标
    QPoint nodePos = calculateNodePos(node, depth, xStart, xEnd);
    // 分割x范围为左右子树的x范围（中间点作为分割线）
    int xMid = (xStart + xEnd) / 2;

    // 2. 递归绘制左子树和右子树（先绘子树，避免子树被父节点遮挡）
    drawTree(painter, node->left, depth + 1, xStart, xMid);
    drawTree(painter, node->right, depth + 1, xMid, xEnd);

    // 3. 绘制当前节点与子节点的连线
    painter.setPen(QPen(Qt::black, 2)); // 连线样式：黑色、2px宽度
    // 绘制左子节点连线
    if (node->left) {
        QPoint leftPos = calculateNodePos(node->left, depth + 1, xStart, xMid);
        painter.drawLine(nodePos, leftPos); // 从父节点到左子节点的连线
    }
    // 绘制右子节点连线
    if (node->right) {
        QPoint rightPos = calculateNodePos(node->right, depth + 1, xMid, xEnd);
        painter.drawLine(nodePos, rightPos); // 从父节点到右子节点的连线
    }

    // 4. 绘制当前节点（椭圆 + 居中文字）
    // 设置节点样式：黑色边框，浅灰色填充
    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::lightGray);
    // 绘制椭圆节点：参数为（左上角x, 左上角y, 宽度, 高度），基于中心坐标计算
    painter.drawEllipse(nodePos.x() - NODE_WIDTH/2, nodePos.y() - NODE_HEIGHT/2,
                        NODE_WIDTH, NODE_HEIGHT);

    // 绘制节点文字（数字居中显示）
    QFont font;
    font.setPointSize(12); // 字体大小
    painter.setFont(font);
    painter.setPen(Qt::black); // 文字颜色
    // 用矩形区域让文字居中：矩形范围与节点椭圆一致
    painter.drawText(QRect(nodePos.x() - NODE_WIDTH/2, nodePos.y() - NODE_HEIGHT/2,
                           NODE_WIDTH, NODE_HEIGHT),
                     Qt::AlignCenter, // 居中对齐
                     QString::number(node->data)); // 节点数据转为字符串
}
