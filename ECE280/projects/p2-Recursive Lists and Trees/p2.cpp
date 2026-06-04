#include "p2.h"
#include <iostream>
#include <cstdlib>

using std::cout;

namespace {

ListNode* copy_list(const ListNode* list) {
    if (list == nullptr) {
        return nullptr;
    }
    return new ListNode{list->val, copy_list(list->next)};
}

void list_print_helper(const ListNode *list) {
    if (list == nullptr) {
        return;
    }
    cout << list->val << " ";
    list_print_helper(list->next);
}

ListNode* reverse_helper(const ListNode *list, ListNode *acc) {
    if (list == nullptr) {
        return acc;
    }
    return reverse_helper(list->next, new ListNode{list->val, acc});
}

ListNode* chop_helper(const ListNode *list, unsigned int keep) {
    if (keep == 0 || list == nullptr) {
        return nullptr;
    }
    return new ListNode{list->val, chop_helper(list->next, keep - 1)};
}

int find_index(const int *arr, int n, int val, int curr) {
    if (n == 0) {
        return -1;
    }
    if (arr[0] == val) {
        return curr;
    }
    return find_index(arr + 1, n - 1, val, curr + 1);
}

void print_spaces(int n) {
    if (n <= 0) {
        return;
    }
    cout << " ";
    print_spaces(n - 1);
}

void tree_print_helper(const TreeNode *tree, int depth) {
    if (tree == nullptr) {
        return;
    }
    tree_print_helper(tree->right, depth + 1);
    print_spaces(4 * depth);
    cout << tree->val << "\n";
    tree_print_helper(tree->left, depth + 1);
}

int max_int(int val1, int val2) {
    return val1 > val2 ? val1 : val2;
}

int min_int(int val1, int val2) {
    return val1 < val2 ? val1 : val2;
}

ListNode* traversal_helper(const TreeNode *tree, ListNode *acc) {
    if (tree == nullptr) {
        return acc;
    }
    ListNode *after_right = traversal_helper(tree->right, acc);
    ListNode *with_mid = new ListNode{tree->val, after_right};
    return traversal_helper(tree->left, with_mid);
}

TreeNode* copy_tree(const TreeNode *tree) {
    if (tree == nullptr) {
        return nullptr;
    }
    return new TreeNode{tree->val, copy_tree(tree->left), copy_tree(tree->right)};
}

}  // namespace

ListNode *list_construct(const int *arr, int n) {
    if (n <= 0) {
        return nullptr;
    }
    return new ListNode{arr[0], list_construct(arr + 1, n - 1)};
}

void list_destroy(ListNode *list) {
    if (list == nullptr) {
        return;
    }
    list_destroy(list->next);
    delete list;
}

void list_print(const ListNode *list) {
    cout << "( ";
    list_print_helper(list);
    cout << ")\n";
}

int size(const ListNode *list) {
    if (list == nullptr) {
        return 0;
    }
    return 1 + size(list->next);
}

int sum(const ListNode *list) {
    if (list == nullptr) {
        return 0;
    }
    return list->val + sum(list->next);
}

int product(const ListNode *list) {
    if (list == nullptr) {
        return 1;
    }
    return list->val * product(list->next);
}

ListNode *reverse(const ListNode *list) {
    return reverse_helper(list, nullptr);
}

ListNode *append(const ListNode *list1, const ListNode *list2) {
    if (list1 == nullptr) {
        return copy_list(list2);
    }
    return new ListNode{list1->val, append(list1->next, list2)};
}

ListNode *filter_odd(const ListNode *list) {
    if (list == nullptr) {
        return nullptr;
    }
    if (list->val % 2 != 0) {
        return new ListNode{list->val, filter_odd(list->next)};
    }
    return filter_odd(list->next);
}

ListNode *filter_even(const ListNode *list) {
    if (list == nullptr) {
        return nullptr;
    }
    if (list->val % 2 == 0) {
        return new ListNode{list->val, filter_even(list->next)};
    }
    return filter_even(list->next);
}

ListNode *filter(const ListNode *list, bool (*fn)(int)) {
    if (list == nullptr) {
        return nullptr;
    }
    if (fn(list->val)) {
        return new ListNode{list->val, filter(list->next, fn)};
    }
    return filter(list->next, fn);
}

ListNode *insert_list(const ListNode *first, const ListNode *second, unsigned int n) {
    if (n == 0) {
        return append(second, first);
    }
    if (first == nullptr) {
        return nullptr;
    }
    return new ListNode{first->val, insert_list(first->next, second, n - 1)};
}

ListNode *chop(const ListNode *list, unsigned int n) {
    return chop_helper(list, static_cast<unsigned int>(size(list)) - n);
}

TreeNode *tree_construct(const int *preorder, const int *inorder, int n) {
    if (n <= 0) {
        return nullptr;
    }
    const int root_val = preorder[0];
    const int left_n = find_index(inorder, n, root_val, 0);
    const int right_n = n - left_n - 1;

    TreeNode *left_tree = tree_construct(preorder + 1, inorder, left_n);
    TreeNode *right_tree = tree_construct(preorder + 1 + left_n, inorder + left_n + 1, right_n);

    return new TreeNode{root_val, left_tree, right_tree};
}

void tree_destroy(TreeNode *tree) {
    if (tree == nullptr) {
        return;
    }
    tree_destroy(tree->left);
    tree_destroy(tree->right);
    delete tree;
}

void tree_print(const TreeNode *tree) {
    tree_print_helper(tree, 0);
}

int tree_sum(const TreeNode *tree) {
    if (tree == nullptr) {
        return 0;
    }
    return tree->val + tree_sum(tree->left) + tree_sum(tree->right);
}

bool tree_search(const TreeNode *tree, int key) {
    if (tree == nullptr) {
        return false;
    }
    if (tree->val == key) {
        return true;
    }
    return tree_search(tree->left, key) || tree_search(tree->right, key);
}

int depth(const TreeNode *tree) {
    if (tree == nullptr) {
        return 0;
    }
    return 1 + max_int(depth(tree->left), depth(tree->right));
}

int tree_min(const TreeNode *tree) {
    int min_val = tree->val;
    if (tree->left != nullptr) {
        const int l_min = tree_min(tree->left);
        min_val = min_int(l_min, min_val);
    }
    if (tree->right != nullptr) {
        const int r_min = tree_min(tree->right);
        min_val = min_int(r_min, min_val);
    }
    return min_val;
}

ListNode *traversal(const TreeNode *tree) {
    return traversal_helper(tree, nullptr);
}

bool tree_hasPathSum(const TreeNode *tree, int target) {
    if (tree == nullptr) {
        return false;
    }
    if (tree->left == nullptr && tree->right == nullptr) {
        return target == tree->val;
    }
    return tree_hasPathSum(tree->left, target - tree->val) ||
           tree_hasPathSum(tree->right, target - tree->val);
}

bool covered_by(const TreeNode *tree1, const TreeNode *tree2) {
    if (tree1 == nullptr) {
        return true;
    }
    if (tree2 == nullptr) {
        return false;
    }
    if (tree1->val != tree2->val) {
        return false;
    }
    return covered_by(tree1->left, tree2->left) && covered_by(tree1->right, tree2->right);
}

bool contained_by(const TreeNode *tree1, const TreeNode *tree2) {
    if (covered_by(tree1, tree2)) {
        return true;
    }
    if (tree2 == nullptr) {
        return false;
    }
    return contained_by(tree1, tree2->left) || contained_by(tree1, tree2->right);
}

TreeNode *insert_tree(int elt, const TreeNode *tree) {
    if (tree == nullptr) {
        return new TreeNode{elt, nullptr, nullptr};
    }
    if (elt < tree->val) {
        return new TreeNode{tree->val, insert_tree(elt, tree->left), copy_tree(tree->right)};
    }
    return new TreeNode{tree->val, copy_tree(tree->left), insert_tree(elt, tree->right)};
}
