#include "../include/shop.hpp"
#include "../include/exceptions.hpp"

void Shop::insertHelper(std::unique_ptr<Node>& node, std::unique_ptr<Item> item) {
    if (!node) {
        node = std::make_unique<Node>(std::move(item));
        return;
    }

    if (item->getValue() < node->item->getValue())
        insertHelper(node->left, std::move(item));
    else
        insertHelper(node->right, std::move(item));
}

void Shop::add(std::unique_ptr<Item> item) {
    insertHelper(root, std::move(item));
    size++;
}

void Shop::printHelper(const Node* node) const {
    if (!node) return;

    printHelper(node->left.get());

    std::cout << "  " << *node->item << " (" << node->item->getValue() << "g)\n";

    printHelper(node->right.get());
}

std::unique_ptr<Item> Shop::extractMinHelper(std::unique_ptr<Node>& node) {
    if (!node->left) {
        auto result = std::move(node->item);
        node = std::move(node->right);
        return result;
    }
    return extractMinHelper(node->left);
}

std::unique_ptr<Item> Shop::buyCheapest() {
    if (!root) throw GameException("Shop is empty");

    size--;

    return extractMinHelper(root);
}
