#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

// 二叉树节点结构（存储 数据与左右子指针）
template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(T val) : data(val), left(nullptr), right(nullptr) {}
};

// 二叉树操作类 封装BinaryTree类
template <typename T>
class BinaryTree {
public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroyTree(root); }

    // 1. 先序构建（带空标记，比如 -1 表示空）
    void buildFromPreorder(const std::vector<T>& preorder, T nullMarker);

    // 2. 递归遍历
    std::vector<T> preorderRecursive();
    std::vector<T> inorderRecursive();
    std::vector<T> postorderRecursive();

    // 3. 非递归遍历
    std::vector<T> preorderNonRecursive();
    std::vector<T> inorderNonRecursive();
    std::vector<T> postorderNonRecursive();

    // 4. 层次遍历
    std::vector<T> levelOrder();

    // 5. 统计
    int getNodeCount();
    int getLeafCount();
    int getDepth();

    // 6. 查找
    bool findNode(T value);

    // 给可视化用，获取根节点
    TreeNode<T>* getRoot() const { return root; }

    // ========== 新增：设置根节点（支持插入/随机生成树功能） ==========
    void setRoot(TreeNode<T>* newRoot) {
        // 先销毁原有树，避免内存泄漏
        destroyTree(root);
        root = newRoot;
    }

private:
    TreeNode<T>* root;

    // 辅助函数（递归构建、遍历、统计等）
    // ========== 修改：将int& index改为size_t& index（解决有符号/无符号警告） ==========
    TreeNode<T>* buildPreorderHelper(const std::vector<T>& preorder, size_t& index, T nullMarker);
    void preorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& result);
    void inorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& result);
    void postorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& result);
    int nodeCountHelper(TreeNode<T>* node);
    int leafCountHelper(TreeNode<T>* node);
    int depthHelper(TreeNode<T>* node);
    bool findNodeHelper(TreeNode<T>* node, T value);
    void destroyTree(TreeNode<T>* node);
};

// 模板类实现（因模板特性，一般头文件里实现，或显式实例化，这里为简洁放头文件）
template <typename T>
void BinaryTree<T>::buildFromPreorder(const std::vector<T>& preorder, T nullMarker) {
    // ========== 修改：int index改为size_t index（匹配helper的参数类型） ==========
    size_t index = 0;
    root = buildPreorderHelper(preorder, index, nullMarker);
}

template <typename T>
// ========== 修改：int& index改为size_t& index（解决有符号/无符号警告） ==========
TreeNode<T>* BinaryTree<T>::buildPreorderHelper(const std::vector<T>& preorder, size_t& index, T nullMarker) {
    if (index >= preorder.size() || preorder[index] == nullMarker) {
        index++;
        return nullptr;
    }
    TreeNode<T>* node = new TreeNode<T>(preorder[index++]);
    node->left = buildPreorderHelper(preorder, index, nullMarker);
    node->right = buildPreorderHelper(preorder, index, nullMarker);
    return node;
}

// 递归前序遍历实现
template <typename T>
std::vector<T> BinaryTree<T>::preorderRecursive() {
    std::vector<T> res;     // 存储遍历结果的向量
    preorderRecursiveHelper(root, res);     // 调用辅助函数进行递归遍历
    return res;
}

template <typename T>
void BinaryTree<T>::preorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& res) {
    if (!node) return;       // 递归终止条件：节点为空
    res.push_back(node->data);     // 访问当前节点（根）
    preorderRecursiveHelper(node->left, res);       // 递归遍历左子树
    preorderRecursiveHelper(node->right, res);
}

template <typename T>
std::vector<T> BinaryTree<T>::inorderRecursive() {
    std::vector<T> res;
    inorderRecursiveHelper(root, res);
    return res;
}

// 递归中序遍历实现
template <typename T>
void BinaryTree<T>::inorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& res) {
    if (!node) return;
    inorderRecursiveHelper(node->left, res);
    res.push_back(node->data);
    inorderRecursiveHelper(node->right, res);
}

// 递归后序遍历实现
template <typename T>
std::vector<T> BinaryTree<T>::postorderRecursive() {
    std::vector<T> res;
    postorderRecursiveHelper(root, res);
    return res;
}

template <typename T>
void BinaryTree<T>::postorderRecursiveHelper(TreeNode<T>* node, std::vector<T>& res) {
    if (!node) return;
    postorderRecursiveHelper(node->left, res);
    postorderRecursiveHelper(node->right, res);
    res.push_back(node->data);
}

template <typename T>
std::vector<T> BinaryTree<T>::preorderNonRecursive() {
    std::vector<T> res;
    if (!root) return res;      // 空树直接返回
    std::stack<TreeNode<T>*> stk;      // 存储节点指针的栈
    stk.push(root);           // 根节点入栈
    while (!stk.empty()) {       // 栈不为空时循环
        TreeNode<T>* node = stk.top();      // 取出栈顶节点
        stk.pop();
        res.push_back(node->data);      // 访问当前节点
        if (node->right) stk.push(node->right);
        if (node->left) stk.push(node->left);
    }
    return res;
}

// 非递归中序遍历（栈实现）
template <typename T>
std::vector<T> BinaryTree<T>::inorderNonRecursive() {
    std::vector<T> res;
    std::stack<TreeNode<T>*> stk;
    TreeNode<T>* cur = root;       // 遍历指针，初始指向根节点
    while (cur || !stk.empty()) {
         // 1. 先遍历到最左子节点，沿途节点入栈
        while (cur) {
            stk.push(cur);
            cur = cur->left;
        }
        // 2. 取出栈顶节点（最左节点），访问它
        cur = stk.top();
        stk.pop();
        res.push_back(cur->data);
        cur = cur->right;
    }
    return res;
}
// 非递归后序遍历（双栈法）
template <typename T>
std::vector<T> BinaryTree<T>::postorderNonRecursive() {
    std::vector<T> res;
    if (!root) return res;
    std::stack<TreeNode<T>*> stk1, stk2;     // 两个辅助栈
    stk1.push(root);       // 根节点入第一个栈
    while (!stk1.empty()) {      // 处理第一个栈
        TreeNode<T>* node = stk1.top();
        stk1.pop();
        stk2.push(node);
        if (node->left) stk1.push(node->left);
        if (node->right) stk1.push(node->right);
    }
    // 遍历第二个栈，得到后序遍历结果
    while (!stk2.empty()) {
        res.push_back(stk2.top()->data);
        stk2.pop();
    }
    return res;
}
// 层序遍历（队列实现，广度优先）
template <typename T>
std::vector<T> BinaryTree<T>::levelOrder() {
    std::vector<T> res;
    if (!root) return res;
    std::queue<TreeNode<T>*> q;     // 存储节点指针的队列
    q.push(root);
    while (!q.empty()) {      // 队列不为空时循环
        TreeNode<T>* node = q.front();
        q.pop();
        res.push_back(node->data);
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
    return res;
}

template <typename T>
int BinaryTree<T>::getNodeCount() {
    return nodeCountHelper(root);
}

template <typename T>
int BinaryTree<T>::nodeCountHelper(TreeNode<T>* node) {
    if (!node) return 0;
    return 1 + nodeCountHelper(node->left) + nodeCountHelper(node->right);
}

template <typename T>
int BinaryTree<T>::getLeafCount() {
    return leafCountHelper(root);
}
// 统计叶子节点数辅助函数（递归）
template <typename T>
int BinaryTree<T>::leafCountHelper(TreeNode<T>* node) {
    if (!node) return 0;
    if (!node->left && !node->right) return 1;
    return leafCountHelper(node->left) + leafCountHelper(node->right);
}

template <typename T>
int BinaryTree<T>::getDepth() {
    return depthHelper(root);
}
// 计算树深度辅助函数（递归）
template <typename T>
int BinaryTree<T>::depthHelper(TreeNode<T>* node) {
    if (!node) return 0;
    return 1 + std::max(depthHelper(node->left), depthHelper(node->right));
}
// 查找指定值的节点（对外接口）
template <typename T>
bool BinaryTree<T>::findNode(T value) {
    return findNodeHelper(root, value);
}
// 查找节点辅助函数（递归）
template <typename T>
bool BinaryTree<T>::findNodeHelper(TreeNode<T>* node, T value) {
    if (!node) return false;
    if (node->data == value) return true;
    return findNodeHelper(node->left, value) || findNodeHelper(node->right, value);
}

template <typename T>
void BinaryTree<T>::destroyTree(TreeNode<T>* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

#endif // BINARYTREE_H
