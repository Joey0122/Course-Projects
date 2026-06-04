#ifndef P2_H
#define P2_H

struct ListNode {
    int val;
    ListNode *next;
};  // ListNode

ListNode *list_construct(const int *arr, int n);
void list_destroy(ListNode *list);
void list_print(const ListNode *list);
int size(const ListNode *list);
int sum(const ListNode *list);
int product(const ListNode *list);
ListNode *reverse(const ListNode *list);
ListNode *append(const ListNode *list1, const ListNode *list2);
ListNode *filter_odd(const ListNode *list);
ListNode *filter_even(const ListNode *list);
ListNode *filter(const ListNode *list, bool (*fn)(int));
ListNode *insert_list(const ListNode *first, const ListNode *second, unsigned int n);
ListNode *chop(const ListNode *list, unsigned int n);


struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
};  // TreeNode

TreeNode *tree_construct(const int *preorder, const int *inorder, int n);
void tree_destroy(TreeNode *tree);
void tree_print(const TreeNode *tree);
int tree_sum(const TreeNode *tree);
bool tree_search(const TreeNode *tree, int key);
int depth(const TreeNode *tree);
int tree_min(const TreeNode *tree);
ListNode *traversal(const TreeNode *tree);
bool tree_hasPathSum(const TreeNode *tree, int target);
bool covered_by(const TreeNode *tree1, const TreeNode *tree2);
bool contained_by(const TreeNode *tree1, const TreeNode *tree2);
TreeNode *insert_tree(int elt, const TreeNode *tree);

#endif
