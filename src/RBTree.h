#ifndef RBTREE_H
#define RBTREE_H

#include <string>
#include <fstream>

struct FloodRecord {
    std::string zoneID;
    std::string district;
    std::string river;
    std::string date;
    int floodLevel;
    int damageScore;
    int casualties;

    FloodRecord() {}
    FloodRecord(std::string z, std::string d, std::string r, std::string dt, int fl, int ds, int c)
        : zoneID(z), district(d), river(r), date(dt), floodLevel(fl), damageScore(ds), casualties(c) {}
};

struct Node {
    FloodRecord data;
    Node* left;
    Node* right;
    bool isRed;

    Node(FloodRecord d);
};

class RBTree {
private:
    Node* root;
    void inorderTraversal(Node* node);
    Node* insert(Node* root, FloodRecord data);
    Node* deleteNode(Node* root, std::string zoneID, std::string date);
    void saveToFile(Node* node, std::ofstream& file);

public:
    RBTree();
    void insert(FloodRecord data);
    void deleteRecord(std::string zoneID, std::string date);
    void inorder();
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
};

#endif