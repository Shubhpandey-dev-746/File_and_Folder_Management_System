#pragma once

#include <string>
#include <vector>

struct Node
{
    std::string name;
    bool isFolder;
    std::vector<Node*> children;
    Node* parent;

    Node(std::string nodeName, bool folder, Node* parentNode = nullptr)
        : name(nodeName), isFolder(folder), parent(parentNode)
    {
    }
};

Node* createRoot();
void addFolder(Node* parent, std::string name);
void addFile(Node* parent, std::string name);
void deleteNode(Node* node);
void deleteTree(Node* node);
