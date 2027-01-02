#include "include/tree.h"

#include <algorithm>
#include <iostream>

using std::cout;
using std::string;

Node* createRoot()
{
    return new Node("Root", true, nullptr);
}

// Files and folders follow the same insertion rules.
static void addChild(Node* parent, const string& name, bool isFolder)
{
    if (parent == nullptr || !parent->isFolder)
    {
        cout << "Choose a valid folder first.\n";
        return;
    }

    if (name.empty() || name.find('/') != string::npos)
    {
        cout << "Enter a non-empty name without '/'.\n";
        return;
    }

    for (Node* child : parent->children)
    {
        if (child->name == name)
        {
            cout << "This folder already contains " << name << ".\n";
            return;
        }
    }

    Node* newChild = new Node(name, isFolder, parent);
    parent->children.push_back(newChild);
}

void addFolder(Node* parent, string name)
{
    addChild(parent, name, true);
}

void addFile(Node* parent, string name)
{
    addChild(parent, name, false);
}

void deleteTree(Node* node)
{
    if (node == nullptr)
    {
        return;
    }

    // Free the children before deleting their parent.
    for (Node* child : node->children)
    {
        deleteTree(child);
    }

    delete node;
}

void deleteNode(Node* node)
{
    if (node == nullptr)
    {
        cout << "No item selected.\n";
        return;
    }

    if (node->parent == nullptr)
    {
        cout << "Root cannot be deleted.\n";
        return;
    }

    auto& siblings = node->parent->children;
    auto position = std::find(siblings.begin(), siblings.end(), node);

    if (position == siblings.end())
    {
        return;
    }

    // Remove the link before freeing the subtree.
    siblings.erase(position);
    deleteTree(node);
}
