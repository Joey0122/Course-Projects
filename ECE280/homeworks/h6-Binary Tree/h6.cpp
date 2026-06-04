#include "h6.h"
#include <algorithm>
#include <new>

namespace {
void remove_nodes(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    remove_nodes(node->left);
    remove_nodes(node->right);
    delete node;
}

TreeNode* copy_nodes(TreeNode* node) {
    if (node == nullptr) {
        return nullptr;
    }

    TreeNode* left_copy = nullptr;
    TreeNode* right_copy = nullptr;

    try {
        left_copy = copy_nodes(node->left);
        right_copy = copy_nodes(node->right);
        return new TreeNode{node->val, left_copy, right_copy};
    } catch (...) {
        remove_nodes(left_copy);
        remove_nodes(right_copy);
        throw;
    }
}

bool equal_nodes(TreeNode* n1, TreeNode* n2) {
    if (n1 == nullptr && n2 == nullptr) {
        return true;
    }
    if (n1 == nullptr || n2 == nullptr) {
        return false;
    }
    return (n1->val == n2->val) && equal_nodes(n1->left, n2->left) && equal_nodes(n1->right, n2->right);
}

int sum_nodes(TreeNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return node->val + sum_nodes(node->left) + sum_nodes(node->right);
}

int depth_nodes(TreeNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + std::max(depth_nodes(node->left), depth_nodes(node->right));
}

void print_nodes(std::ostream& os, TreeNode* node, bool& first) {
    if (node == nullptr) {
        return;
    }
    print_nodes(os, node->left, first);
    if (!first) {
        os << " ";
    }
    os << node->val;
    first = false;
    print_nodes(os, node->right, first);
}
}  // namespace

BinaryTree::BinaryTree() : root(nullptr) {}

BinaryTree::BinaryTree(int val) : root(new TreeNode{val, nullptr, nullptr}) {}

BinaryTree::BinaryTree(int val, const BinaryTree &left, const BinaryTree &right) : root(nullptr) {
    TreeNode* left_copy = nullptr;
    TreeNode* right_copy = nullptr;
    try {
        left_copy = copy_nodes(left.root);
        right_copy = copy_nodes(right.root);
        root = new TreeNode{val, left_copy, right_copy};
    } catch (...) {
        remove_nodes(left_copy);
        remove_nodes(right_copy);
        throw;
    }
}

BinaryTree::BinaryTree(const BinaryTree &other) : root(copy_nodes(other.root)) {}

BinaryTree &BinaryTree::operator=(const BinaryTree &other) {
    if (this != &other) {
        TreeNode* new_root = copy_nodes(other.root);
        remove_nodes(root);
        root = new_root;
    }
    return *this;
}

BinaryTree::~BinaryTree() {
    remove_nodes(root);
}

bool BinaryTree::operator==(const BinaryTree &other) const {
    return equal_nodes(root, other.root);
}

bool BinaryTree::operator!=(const BinaryTree &other) const {
    return !equal_nodes(root, other.root);
}

bool BinaryTree::isEmpty() const {
    return root == nullptr;
}

int BinaryTree::sum() const {
    return sum_nodes(root);
}

int BinaryTree::depth() const {
    return depth_nodes(root);
}

std::ostream &operator<<(std::ostream &os, const BinaryTree &tree) {
    bool first = true;
    print_nodes(os, tree.root, first);
    return os;
}

TreeNode *BinaryTree::copy(TreeNode *root) const {
    (void) this;
    return copy_nodes(root);
}

void BinaryTree::removeAll(TreeNode *root) const {
    (void) this;
    remove_nodes(root);
}

bool BinaryTree::equal(TreeNode *root, TreeNode *other) const {
    (void) this;
    return equal_nodes(root, other);
}
