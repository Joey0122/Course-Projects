#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <stdexcept>
#include "p2.h"

using std::cin;
using std::cout;
using std::string;
using std::map;
using std::vector;

namespace {

bool pred_odd(int val) {
    return val % 2 != 0;
}

bool pred_even(int val) {
    return val % 2 == 0;
}

void print_bool(bool val) {
    cout << (val ? "true" : "false") << '\n';
}

void store_list(map<string, ListNode*>& lists, const string& name, ListNode* list) {
    if (lists.find(name) != lists.end()) {
        list_destroy(lists.at(name));
    }
    lists[name] = list;
}

void store_tree(map<string, TreeNode*>& trees, const string& name, TreeNode* tree) {
    if (trees.find(name) != trees.end()) {
        tree_destroy(trees.at(name));
    }
    trees[name] = tree;
}

void handle_list_new(map<string, ListNode*>& lists) {
    string name;
    int num_items = 0;
    cin >> name >> num_items;
    vector<int> arr(static_cast<size_t>(num_items));
    for (size_t i = 0; i < static_cast<size_t>(num_items); ++i) {
        cin >> arr.at(i);
    }
    store_list(lists, name, list_construct(arr.data(), num_items));
}

void handle_list_command(const string& cmd, map<string, ListNode*>& lists) {
    if (cmd == "LIST_NEW") {
        handle_list_new(lists);
    } else if (cmd == "LIST_DEL") {
        string name;
        cin >> name;
        if (lists.find(name) != lists.end()) {
            list_destroy(lists.at(name));
            lists.erase(name);
        }
    } else if (cmd == "LIST_PRINT") {
        string name;
        cin >> name;
        list_print(lists.at(name));
    } else if (cmd == "LIST_SIZE") {
        string name;
        cin >> name;
        cout << size(lists.at(name)) << '\n';
    } else if (cmd == "LIST_SUM") {
        string name;
        cin >> name;
        cout << sum(lists.at(name)) << '\n';
    } else if (cmd == "LIST_PRODUCT") {
        string name;
        cin >> name;
        cout << product(lists.at(name)) << '\n';
    } else if (cmd == "LIST_REVERSE") {
        string dst_name;
        string src_name;
        cin >> dst_name >> src_name;
        store_list(lists, dst_name, reverse(lists.at(src_name)));
    } else if (cmd == "LIST_APPEND") {
        string dst_name;
        string src1;
        string src2;
        cin >> dst_name >> src1 >> src2;
        store_list(lists, dst_name, append(lists.at(src1), lists.at(src2)));
    } else if (cmd == "LIST_FILTER_ODD") {
        string dst_name;
        string src_name;
        cin >> dst_name >> src_name;
        store_list(lists, dst_name, filter_odd(lists.at(src_name)));
    } else if (cmd == "LIST_FILTER_EVEN") {
        string dst_name;
        string src_name;
        cin >> dst_name >> src_name;
        store_list(lists, dst_name, filter_even(lists.at(src_name)));
    } else if (cmd == "LIST_FILTER") {
        string dst_name;
        string src_name;
        string pred;
        cin >> dst_name >> src_name >> pred;
        if (pred == "ODD") {
            store_list(lists, dst_name, filter(lists.at(src_name), pred_odd));
        } else if (pred == "EVEN") {
            store_list(lists, dst_name, filter(lists.at(src_name), pred_even));
        }
    } else if (cmd == "LIST_INSERT") {
        string dst_name;
        string src1;
        string src2;
        unsigned int num_items = 0;
        cin >> dst_name >> src1 >> src2 >> num_items;
        store_list(lists, dst_name, insert_list(lists.at(src1), lists.at(src2), num_items));
    } else if (cmd == "LIST_CHOP") {
        string dst_name;
        string src_name;
        unsigned int num_items = 0;
        cin >> dst_name >> src_name >> num_items;
        store_list(lists, dst_name, chop(lists.at(src_name), num_items));
    }
}

void handle_tree_new(map<string, TreeNode*>& trees) {
    string name;
    int num_items = 0;
    cin >> name >> num_items;
    vector<int> preorder_arr(static_cast<size_t>(num_items));
    vector<int> inorder_arr(static_cast<size_t>(num_items));
    for (size_t i = 0; i < static_cast<size_t>(num_items); ++i) {
        cin >> preorder_arr.at(i);
    }
    for (size_t i = 0; i < static_cast<size_t>(num_items); ++i) {
        cin >> inorder_arr.at(i);
    }
    store_tree(trees, name, tree_construct(preorder_arr.data(), inorder_arr.data(), num_items));
}

void handle_tree_command(const string& cmd, map<string, TreeNode*>& trees, map<string, ListNode*>& lists) {
    if (cmd == "TREE_NEW") {
        handle_tree_new(trees);
    } else if (cmd == "TREE_DEL") {
        string name;
        cin >> name;
        if (trees.find(name) != trees.end()) {
            tree_destroy(trees.at(name));
            trees.erase(name);
        }
    } else if (cmd == "TREE_PRINT") {
        string name;
        cin >> name;
        tree_print(trees.at(name));
    } else if (cmd == "TREE_SUM") {
        string name;
        cin >> name;
        cout << tree_sum(trees.at(name)) << '\n';
    } else if (cmd == "TREE_SEARCH") {
        string name;
        int key = 0;
        cin >> name >> key;
        print_bool(tree_search(trees.at(name), key));
    } else if (cmd == "TREE_DEPTH") {
        string name;
        cin >> name;
        cout << depth(trees.at(name)) << '\n';
    } else if (cmd == "TREE_MIN") {
        string name;
        cin >> name;
        cout << tree_min(trees.at(name)) << '\n';
    } else if (cmd == "TREE_TRAVERSAL") {
        string dst_name;
        string src_name;
        cin >> dst_name >> src_name;
        store_list(lists, dst_name, traversal(trees.at(src_name)));
    } else if (cmd == "TREE_PATHSUM") {
        string name;
        int target = 0;
        cin >> name >> target;
        print_bool(tree_hasPathSum(trees.at(name), target));
    } else if (cmd == "TREE_INSERT") {
        string dst_name;
        string src_name;
        int elt = 0;
        cin >> dst_name >> src_name >> elt;
        store_tree(trees, dst_name, insert_tree(elt, trees.at(src_name)));
    } else if (cmd == "TREE_COVERED") {
        string name_a;
        string name_b;
        cin >> name_a >> name_b;
        print_bool(covered_by(trees.at(name_a), trees.at(name_b)));
    } else if (cmd == "TREE_CONTAINED") {
        string name_a;
        string name_b;
        cin >> name_a >> name_b;
        print_bool(contained_by(trees.at(name_a), trees.at(name_b)));
    }
}

}  // namespace

int main() {
    try {
        map<string, ListNode*> lists;
        map<string, TreeNode*> trees;
        string cmd;

        while (cin >> cmd) {
            if (cmd.find("LIST") == 0) {
                handle_list_command(cmd, lists);
            } else if (cmd.find("TREE") == 0) {
                handle_tree_command(cmd, trees, lists);
            }
        }

        for (auto const& [name, list] : lists) {
            list_destroy(list);
        }
        for (auto const& [name, tree] : trees) {
            tree_destroy(tree);
        }
    } catch (...) {
        return 1;
    }
    return 0;
}
