#ifndef BINARYTREEWIDGET_H
#define BINARYTREEWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPoint>
#include <QFont>
#include <QPaintEvent> // 必须包含，识别QPaintEvent

// 提前声明模板结构，避免MOC解析失败
template <typename T>
struct TreeNode;

// 用typedef简化模板类型，解决MOC识别问题
typedef TreeNode<int> IntTreeNode;

// 包含binarytree.h（放在声明之后）
#include "binarytree.h"

class BinaryTreeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BinaryTreeWidget(QWidget *parent = nullptr);

    // 改用typedef后的类型，设置要绘制的二叉树根节点
    void setTreeRoot(IntTreeNode* root);

protected:
    // 重写绘制事件，触发树的绘制
    void paintEvent(QPaintEvent *event) override;

private:
    // 二叉树根节点
    IntTreeNode* root;
    // 可视化常量（节点大小、间距，const static确保作用域）
    const static int NODE_WIDTH = 35;     // 缩小节点宽度（原40）
    const static int NODE_HEIGHT = 35;    // 缩小节点高度（原40）
    const static int HORIZONTAL_SPACE = 50; // 水平间距（备用）
    const static int VERTICAL_SPACE = 60;  // 减小垂直间距（原80），支持更深的树

    // 递归计算节点的绘制位置（基于深度和x范围，返回节点中心坐标）
    QPoint calculateNodePos(IntTreeNode* node, int depth, int xStart, int xEnd);
    // 递归绘制树（核心：绘制节点、连线、子树）
    void drawTree(QPainter& painter, IntTreeNode* node, int depth, int xStart, int xEnd);
};

#endif // BINARYTREEWIDGET_H
