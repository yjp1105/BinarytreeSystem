#ifndef TREE_NODE_H
#define TREE_NODE_H

#include <QPainter>
#include <QPoint>
#include <string>

template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(T val) : data(val), left(nullptr), right(nullptr) {}
};

// 辅助绘图函数（可放到头文件或单独工具类）
template <typename T>
void drawTreeNode(QPainter& painter, TreeNode<T>* node, const QPoint& center, int radius, int levelSpacing, int nodeSpacing) {
    if (!node) return;

    // 绘制当前节点（椭圆 + 文字）
    painter.drawEllipse(center, radius, radius);
    painter.drawText(center.x() - radius/2, center.y() + radius/4, QString::fromStdString(std::to_string(node->data)));

    // 计算子节点位置
    int yOffset = levelSpacing;
    int xLeft = center.x() - nodeSpacing;
    int xRight = center.x() + nodeSpacing;
    QPoint leftCenter(xLeft, center.y() + yOffset);
    QPoint rightCenter(xRight, center.y() + yOffset);

    // 绘制连线
    if (node->left) {
        painter.drawLine(center, leftCenter);
        drawTreeNode(painter, node->left, leftCenter, radius, levelSpacing, nodeSpacing/2);
    }
    if (node->right) {
        painter.drawLine(center, rightCenter);
        drawTreeNode(painter, node->right, rightCenter, radius, levelSpacing, nodeSpacing/2);
    }
}

#endif // TREE_NODE_H
