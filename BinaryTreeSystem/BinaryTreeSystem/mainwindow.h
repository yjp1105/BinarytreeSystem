#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
// 引入二叉树核心类和可视化控件
#include "binarytree.h"
#include "binarytreewidget.h"

// 简化模板节点类型的使用
using IntTreeNode = TreeNode<int>;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 所有槽函数声明
    void onBuildTreeClicked();
    void onExecuteClicked();
    void onFindClicked();
    void onInsertClicked();
    void onDeleteClicked();
    void onTraverseClicked();
    void onGenerateRandomTree();
    void onClearTreeClicked();

private:
    // 所有成员变量声明（与mainwindow.cpp中的控件对应）
    QLineEdit* inputEdit;
    QLineEdit* nullMarkerEdit;
    QLineEdit* valueEdit;
    QLineEdit* findEdit;
    QLineEdit* randomCountEdit;
    QTextEdit* resultEdit;
    QComboBox* traverseCombo;
    BinaryTreeWidget* treeWidget;
    // 二叉树核心逻辑对象（模板实例化为int类型）
    BinaryTree<int> binaryTree;

    // 辅助函数声明
    QString vecToStr(const std::vector<int>& vec);
    IntTreeNode* insertNode(IntTreeNode* root, int value);
    void clearTree(IntTreeNode* root);
    void showTraverseResult(int traverseType);
};

#endif // MAINWINDOW_H
