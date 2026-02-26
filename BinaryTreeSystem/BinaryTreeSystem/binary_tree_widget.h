#ifndef BINARY_TREE_WIDGET_H
#define BINARY_TREE_WIDGET_H

#include "base_tree_widget.h"
#include "tree_node.h"

template <typename T>
class BinaryTreeWidget : public BaseTreeWidget {
public:
    explicit BinaryTreeWidget(QWidget* parent = nullptr) : BaseTreeWidget(parent), root(nullptr) {}

    void setRoot(TreeNode<T>* root) {
        this->root = root;
        update(); // 触发重绘
    }

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);

        if (root) {
            // 初始绘制位置：中心顶部
            QPoint center(width()/2, 50);
            drawTreeNode(painter, root, center, 20, 60, 150);
        }
    }

private:
    TreeNode<T>* root;

    // 假设 drawTreeNode 是一个已实现的函数，用于绘制树节点（你可能需要根据实际完善）
    void drawTreeNode(QPainter& painter, TreeNode<T>* node, QPoint center, int radius, int horizontalSpace, int verticalSpace) {
        // 这里实现具体的绘制逻辑，比如绘制节点、连线等
        // 示例：绘制一个简单的圆形节点
        painter.drawEllipse(center, radius, radius);
        // 可继续完善绘制节点内容、子节点连线等逻辑
    }
};

#endif // BINARY_TREE_WIDGET_H
