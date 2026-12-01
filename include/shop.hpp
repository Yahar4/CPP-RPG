#pragma once 

#include <iostream>
#include "item.hpp"

class Shop {
private:
    struct Node {
            std::unique_ptr<Item> item;
            std::unique_ptr<Node> left, right;
            explicit Node(std::unique_ptr<Item> i) : item(std::move(i)) {}
        };
    std::unique_ptr<Node> root;
    size_t size = 0;

    void insertHelper(std::unique_ptr<Node>& node, std::unique_ptr<Item> item);
    void printHelper(const Node* node) const;
    std::unique_ptr<Item> extractMinHelper(std::unique_ptr<Node>& node);

public:
    Shop() = default;
    void add(std::unique_ptr<Item> item);
    std::unique_ptr<Item> buyCheapest();
    void printSorted() const;
    size_t getSize()  const { return size; }
    bool isEmpty() const { return root == nullptr; }
};
