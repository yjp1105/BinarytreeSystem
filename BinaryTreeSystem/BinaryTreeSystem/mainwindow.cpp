#include "mainwindow.h"
#include <QMessageBox>
#include <sstream>
#include <cstdlib>
#include <ctime>

// 构造函数：完成界面布局和控件初始化
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 1. 主窗口基础设置
    setWindowTitle("二叉树综合操作与可视化系统");
    setMinimumSize(800, 600);
    // 初始化随机数种子
    srand(static_cast<unsigned int>(time(nullptr)));

    // 2. 创建中心部件和主布局
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    // 3. 构建输入区域（先序序列 + 空标记）
    QHBoxLayout* inputLayout = new QHBoxLayout();
    // 3.1 先序序列输入控件
    QLabel* inputLabel = new QLabel("先序序列（空格分隔）：", this);
    inputEdit = new QLineEdit(this);
    inputEdit->setPlaceholderText("例如：1 2 -1 4 -1 -1 3 -1 -1（-1表示空节点）");
    // 3.2 空节点标记输入控件
    QLabel* nullMarkerLabel = new QLabel("空节点标记：", this);
    nullMarkerEdit = new QLineEdit(this);
    nullMarkerEdit->setText("-1"); // 默认空标记为-1
    // 3.3 构建按钮
    QPushButton* buildBtn = new QPushButton("构建二叉树", this);
    connect(buildBtn, &QPushButton::clicked, this, &MainWindow::onBuildTreeClicked);
    // 3.4 将控件添加到输入布局
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(inputEdit);
    inputLayout->addWidget(nullMarkerLabel);
    inputLayout->addWidget(nullMarkerEdit);
    inputLayout->addWidget(buildBtn);
    mainLayout->addLayout(inputLayout);

    // ========== 新增：扩展功能区域（插入、随机生成、清空） ==========
    QHBoxLayout* extendLayout = new QHBoxLayout();
    // 3.5 节点值输入控件（插入/删除/查找）
    QLabel* valueLabel = new QLabel("节点值：", this);
    valueEdit = new QLineEdit(this);
    valueEdit->setPlaceholderText("输入节点值（整数）");
    // 3.6 功能按钮（插入、随机生成、清空）
    QPushButton* insertBtn = new QPushButton("插入节点", this);
    QPushButton* randomBtn = new QPushButton("随机生成树", this);
    QPushButton* clearBtn = new QPushButton("清空树", this);
    // 3.7 随机节点数输入
    QLabel* randomCountLabel = new QLabel("随机节点数：", this);
    randomCountEdit = new QLineEdit(this);
    randomCountEdit->setText("10"); // 默认生成10个节点
    randomCountEdit->setMaximumWidth(80);
    // 绑定信号槽
    connect(insertBtn, &QPushButton::clicked, this, &MainWindow::onInsertClicked);
    connect(randomBtn, &QPushButton::clicked, this, &MainWindow::onGenerateRandomTree);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearTreeClicked);
    // 添加到扩展布局
    extendLayout->addWidget(valueLabel);
    extendLayout->addWidget(valueEdit);
    extendLayout->addWidget(insertBtn);
    extendLayout->addWidget(randomCountLabel);
    extendLayout->addWidget(randomCountEdit);
    extendLayout->addWidget(randomBtn);
    extendLayout->addWidget(clearBtn);
    mainLayout->addLayout(extendLayout);

    // 4. 构建查找区域
    QHBoxLayout* findLayout = new QHBoxLayout();
    QLabel* findLabel = new QLabel("查找节点值：", this);
    findEdit = new QLineEdit(this);
    QPushButton* findBtn = new QPushButton("查找", this);
    connect(findBtn, &QPushButton::clicked, this, &MainWindow::onFindClicked);
    findLayout->addWidget(findLabel);
    findLayout->addWidget(findEdit);
    findLayout->addWidget(findBtn);
    mainLayout->addLayout(findLayout);

    // ========== 新增：遍历方式选择区域 ==========
    QHBoxLayout* traverseLayout = new QHBoxLayout();
    QLabel* traverseLabel = new QLabel("遍历方式：", this);
    traverseCombo = new QComboBox(this);
    traverseCombo->addItems({"递归先序", "非递归先序", "递归中序", "非递归中序", "递归后序", "非递归后序", "层次遍历"});
    QPushButton* traverseBtn = new QPushButton("执行指定遍历", this);
    connect(traverseBtn, &QPushButton::clicked, this, &MainWindow::onTraverseClicked);
    traverseLayout->addWidget(traverseLabel);
    traverseLayout->addWidget(traverseCombo);
    traverseLayout->addWidget(traverseBtn);
    mainLayout->addLayout(traverseLayout);

    // 5. 构建执行操作按钮（遍历 + 统计）
    QPushButton* executeBtn = new QPushButton("执行全部遍历与统计", this);
    connect(executeBtn, &QPushButton::clicked, this, &MainWindow::onExecuteClicked);
    mainLayout->addWidget(executeBtn);

    // 6. 构建结果显示区域
    QLabel* resultLabel = new QLabel("操作结果：", this);
    resultEdit = new QTextEdit(this);
    resultEdit->setReadOnly(true); // 设为只读，防止用户编辑
    mainLayout->addWidget(resultLabel);
    mainLayout->addWidget(resultEdit);

    // 7. 构建二叉树可视化区域（核心修复：设置拉伸权重）
    treeWidget = new BinaryTreeWidget(this);
    mainLayout->addWidget(treeWidget, 1); // 第二个参数1表示占满剩余空间
}

// 析构函数：释放树内存
MainWindow::~MainWindow()
{
    // 清空二叉树，释放内存（binaryTree的析构函数会自动调用destroyTree，这里可简化）
    binaryTree.setRoot(nullptr);
}

// 新增：辅助函数 - 将std::vector<int>转换为QString，用于结果展示
QString MainWindow::vecToStr(const std::vector<int>& vec)
{
    QString res;
    for (int val : vec)
    {
        res += QString::number(val) + " ";
    }
    return res.trimmed(); // 去掉末尾的空格，让显示更整洁
}

// 新增：辅助函数 - 递归插入节点（用于随机生成树）
IntTreeNode* MainWindow::insertNode(IntTreeNode* root, int value)
{
    if (!root)
    {
        return new IntTreeNode(value);
    }
    // 简单的二叉排序树插入规则：小于根节点放左，大于等于放右
    if (value < root->data)
    {
        root->left = insertNode(root->left, value);
    }
    else
    {
        root->right = insertNode(root->right, value);
    }
    return root;
}

// 新增：辅助函数 - 递归清空树（释放内存）
void MainWindow::clearTree(IntTreeNode* root)
{
    if (!root)
    {
        return;
    }
    // 后序遍历释放节点
    clearTree(root->left);
    clearTree(root->right);
    delete root;
}

// 新增：辅助函数 - 展示指定遍历结果
void MainWindow::showTraverseResult(int traverseType)
{
    std::vector<int> res;
    QString traverseName = traverseCombo->currentText();
    switch (traverseType)
    {
        case 0: res = binaryTree.preorderRecursive(); break; // 递归先序
        case 1: res = binaryTree.preorderNonRecursive(); break; // 非递归先序
        case 2: res = binaryTree.inorderRecursive(); break; // 递归中序
        case 3: res = binaryTree.inorderNonRecursive(); break; // 非递归中序
        case 4: res = binaryTree.postorderRecursive(); break; // 递归后序
        case 5: res = binaryTree.postorderNonRecursive(); break; // 非递归后序
        case 6: res = binaryTree.levelOrder(); break; // 层次遍历
        default: break;
    }
    resultEdit->append(QString("=== %1遍历结果 ===").arg(traverseName));
    resultEdit->append(vecToStr(res));
}

// 槽函数：构建二叉树
void MainWindow::onBuildTreeClicked()
{
    // 1. 获取用户输入的先序序列和空标记
    QString inputStr = inputEdit->text().trimmed();
    QString nullMarkerStr = nullMarkerEdit->text().trimmed();
    bool ok;
    int nullMarker = nullMarkerStr.toInt(&ok);
    // 校验空标记是否为整数
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "空节点标记必须是整数！");
        return;
    }

    // 2. 分割输入序列为整数列表
    QStringList strList = inputStr.split(" ", Qt::SkipEmptyParts);
    std::vector<int> preorder;
    for (const QString& s : strList) {
        bool convertOk;
        int val = s.toInt(&convertOk);
        // 校验序列中的元素是否为整数
        if (!convertOk) {
            QMessageBox::warning(this, "输入错误", "序列中必须全是整数！");
            return;
        }
        preorder.push_back(val);
    }

    // 3. 先清空原有树（binaryTree的setRoot会自动销毁原有树，无需手动clearTree）
    // 4. 调用二叉树构建方法
    binaryTree.buildFromPreorder(preorder, nullMarker);
    // 5. 更新可视化组件的根节点，触发重绘
    treeWidget->setTreeRoot(binaryTree.getRoot());
    // 6. 提示构建成功
    resultEdit->append("=== 二叉树构建成功 ===");
}

// 槽函数：执行全部遍历与统计操作
void MainWindow::onExecuteClicked()
{
    // 1. 执行各类遍历操作
    std::vector<int> preRec = binaryTree.preorderRecursive();
    std::vector<int> preNonRec = binaryTree.preorderNonRecursive();
    std::vector<int> inRec = binaryTree.inorderRecursive();
    std::vector<int> inNonRec = binaryTree.inorderNonRecursive();
    std::vector<int> postRec = binaryTree.postorderRecursive();
    std::vector<int> postNonRec = binaryTree.postorderNonRecursive();
    std::vector<int> level = binaryTree.levelOrder();

    // 2. 执行统计操作
    int nodeCount = binaryTree.getNodeCount();
    int leafCount = binaryTree.getLeafCount();
    int depth = binaryTree.getDepth();

    // 3. 将结果转换为字符串并显示（使用辅助函数优化格式）
    std::ostringstream oss;
    oss << "=== 遍历结果 ===" << std::endl;
    oss << "递归先序：" << vecToStr(preRec).toStdString() << std::endl;
    oss << "非递归先序：" << vecToStr(preNonRec).toStdString() << std::endl;
    oss << "递归中序：" << vecToStr(inRec).toStdString() << std::endl;
    oss << "非递归中序：" << vecToStr(inNonRec).toStdString() << std::endl;
    oss << "递归后序：" << vecToStr(postRec).toStdString() << std::endl;
    oss << "非递归后序：" << vecToStr(postNonRec).toStdString() << std::endl;
    oss << "层次遍历：" << vecToStr(level).toStdString() << std::endl;
    oss << "=== 统计结果 ===" << std::endl;
    oss << "节点总数：" << nodeCount << std::endl;
    oss << "叶子节点数：" << leafCount << std::endl;
    oss << "二叉树深度：" << depth << std::endl;

    resultEdit->append(QString::fromStdString(oss.str()));
}

// 槽函数：查找指定节点
void MainWindow::onFindClicked()
{
    // 1. 获取用户输入的查找值
    QString findStr = findEdit->text().trimmed();
    bool ok;
    int value = findStr.toInt(&ok);
    // 校验查找值是否为整数
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "查找的节点值必须是整数！");
        return;
    }

    // 2. 调用二叉树查找方法
    bool found = binaryTree.findNode(value);
    // 3. 显示查找结果
    if (found) {
        resultEdit->append(QString("找到节点值：%1").arg(value));
    } else {
        resultEdit->append(QString("未找到节点值：%1").arg(value));
    }
}

// ========== 新增槽函数：扩展功能 ==========
// 槽函数：插入节点
void MainWindow::onInsertClicked()
{
    bool ok;
    int value = valueEdit->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "请输入有效的整数节点值！");
        return;
    }

    // 1. 获取当前树根节点
    IntTreeNode* root = binaryTree.getRoot();
    // 2. 插入节点（二叉排序树规则）
    root = insertNode(root, value);
    // 3. 设置新根节点（binaryTree的setRoot会自动销毁原有树）
    binaryTree.setRoot(root);
    // 4. 更新可视化
    treeWidget->setTreeRoot(root);
    // 5. 提示
    resultEdit->append(QString("=== 节点%1插入成功 ===").arg(value));
    valueEdit->clear();
}

// 槽函数：删除节点（简化版，可根据需求完善）
void MainWindow::onDeleteClicked()
{
    QMessageBox::information(this, "提示", "删除节点功能可根据二叉树删除规则完善，当前暂未实现！");
}

// 槽函数：执行指定遍历
void MainWindow::onTraverseClicked()
{
    int index = traverseCombo->currentIndex();
    showTraverseResult(index);
}

// 槽函数：随机生成二叉树
void MainWindow::onGenerateRandomTree()
{
    bool ok;
    int count = randomCountEdit->text().toInt(&ok);
    if (!ok || count <= 0 || count > 50) {
        QMessageBox::warning(this, "输入错误", "请输入1~50之间的有效整数作为随机节点数！");
        return;
    }

    // 1. 清空原有树（binaryTree的setRoot会自动销毁）
    // 2. 随机生成节点（二叉排序树）
    IntTreeNode* root = nullptr;
    for (int i = 0; i < count; ++i) {
        int val = rand() % 100; // 生成0~99的随机整数
        root = insertNode(root, val);
    }
    // 3. 设置新根节点
    binaryTree.setRoot(root);
    // 4. 更新可视化
    treeWidget->setTreeRoot(root);
    // 5. 提示
    resultEdit->append(QString("=== 随机生成%1个节点的二叉树成功 ===").arg(count));
}

// 槽函数：清空树
void MainWindow::onClearTreeClicked()
{
    // 1. 设置根节点为空（binaryTree的setRoot会自动销毁原有树）
    binaryTree.setRoot(nullptr);
    // 2. 更新可视化
    treeWidget->setTreeRoot(nullptr);
    // 3. 提示
    resultEdit->append("=== 二叉树已清空 ===");
}
