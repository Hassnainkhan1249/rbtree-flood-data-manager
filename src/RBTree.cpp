#include "RBTree.h"
#include <iostream>
#include <sstream>

Node::Node(FloodRecord d) : data(d), left(nullptr), right(nullptr), isRed(true) {}

RBTree::RBTree() : root(nullptr) {}

void RBTree::inorderTraversal(Node* node) {
    if (!node) return;
    inorderTraversal(node->left);
    std::cout << node->data.zoneID << " | " << node->data.district << " | " << node->data.river << " | "
              << node->data.date << " | " << node->data.floodLevel << " | " << node->data.damageScore << " | "
              << node->data.casualties << "\n";
    inorderTraversal(node->right);
}

Node* RBTree::insert(Node* node, FloodRecord data) {
    if (!node) return new Node(data);
    if (data.date < node->data.date) node->left = insert(node->left, data);
    else node->right = insert(node->right, data);
    return node;
}

void RBTree::insert(FloodRecord data) {
    root = insert(root, data);
}

Node* RBTree::deleteNode(Node* node, std::string zoneID, std::string date) {
    if (!node) return nullptr;
    if (date < node->data.date) node->left = deleteNode(node->left, zoneID, date);
    else if (date > node->data.date) node->right = deleteNode(node->right, zoneID, date);
    else if (zoneID == node->data.zoneID) {
        if (!node->left) return node->right;
        if (!node->right) return node->left;
        Node* successor = node->right;
        while (successor->left) successor = successor->left;
        node->data = successor->data;
        node->right = deleteNode(node->right, successor->data.zoneID, successor->data.date);
    }
    return node;
}

void RBTree::deleteRecord(std::string zoneID, std::string date) {
    root = deleteNode(root, zoneID, date);
}

void RBTree::inorder() {
    inorderTraversal(root);
}

void RBTree::saveToFile(Node* node, std::ofstream& file) {
    if (!node) return;
    saveToFile(node->left, file);
    file << node->data.zoneID << "|" << node->data.district << "|" << node->data.river << "|"
         << node->data.date << "|" << node->data.floodLevel << "|" << node->data.damageScore << "|"
         << node->data.casualties << "\n";
    saveToFile(node->right, file);
}

void RBTree::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) return;
    saveToFile(root, file);
    file.close();
}

void RBTree::loadFromFile(const std::string& filename) {
    std::ifstream infile(filename);
    std::string line;
    while (std::getline(infile, line)) {
        std::stringstream ss(line);
        std::string token;
        std::string zone, district, river, date;
        int flood, damage, casualties;

        std::getline(ss, zone, '|');
        std::getline(ss, district, '|');
        std::getline(ss, river, '|');
        std::getline(ss, date, '|');
        std::getline(ss, token, '|'); flood = std::stoi(token);
        std::getline(ss, token, '|'); damage = std::stoi(token);
        std::getline(ss, token, '|'); casualties = std::stoi(token);

        FloodRecord fr(zone, district, river, date, flood, damage, casualties);
        insert(fr);
    }
    infile.close();
}
