#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>
#include <exception>
#include "h6.h"

int main() {
    try {
        std::unordered_map<std::string, std::unique_ptr<BinaryTree>> trees;
        std::string cmd;

        std::cout << std::boolalpha;

        while (std::cin >> cmd) {
            if (cmd == "NEW_EMPTY") {
                std::string name;
                std::cin >> name;
                trees[name] = std::make_unique<BinaryTree>();
            } else if (cmd == "NEW_VAL") {
                std::string name;
                int val = 0;
                std::cin >> name >> val;
                trees[name] = std::make_unique<BinaryTree>(val);
            } else if (cmd == "NEW_TREE") {
                std::string name;
                std::string left;
                std::string right;
                int val = 0;
                std::cin >> name >> val >> left >> right;
                trees[name] = std::make_unique<BinaryTree>(val, *trees[left], *trees[right]);
            } else if (cmd == "COPY") {
                std::string dst;
                std::string src;
                std::cin >> dst >> src;
                trees[dst] = std::make_unique<BinaryTree>(*trees[src]);
            } else if (cmd == "ASSIGN") {
                std::string dst;
                std::string src;
                std::cin >> dst >> src;
                *trees[dst] = *trees[src];
            } else if (cmd == "SELF_ASSIGN") {
                std::string name;
                std::cin >> name;
                *trees[name] = *trees[name];
            } else if (cmd == "EQUAL") {
                std::string name1;
                std::string name2;
                std::cin >> name1 >> name2;
                std::cout << (*trees[name1] == *trees[name2]) << "\n";
            } else if (cmd == "NOT_EQUAL") {
                std::string name1;
                std::string name2;
                std::cin >> name1 >> name2;
                std::cout << (*trees[name1] != *trees[name2]) << "\n";
            } else if (cmd == "IS_EMPTY") {
                std::string name;
                std::cin >> name;
                std::cout << trees[name]->isEmpty() << "\n";
            } else if (cmd == "SUM") {
                std::string name;
                std::cin >> name;
                std::cout << trees[name]->sum() << "\n";
            } else if (cmd == "DEPTH") {
                std::string name;
                std::cin >> name;
                std::cout << trees[name]->depth() << "\n";
            } else if (cmd == "PRINT") {
                std::string name;
                std::cin >> name;
                std::cout << *trees[name] << "\n";
            }
        }
    } catch (...) {
        return 1;
    }

    return 0;
}
