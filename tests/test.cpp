#include "tree.h"

#include <cassert>
#include <iostream>

using std::cout;

int main()
{
    Node* root = createRoot();
    assert(root->isFolder && root->parent == nullptr);

    addFolder(root, "Documents");
    addFolder(root, "Pictures");
    assert(root->children.size() == 2);

    Node* documents = root->children[0];
    Node* pictures = root->children[1];
    assert(documents->parent == root);

    addFile(documents, "Notes.txt");
    addFolder(documents, "College");
    assert(documents->children.size() == 2);

    Node* notes = documents->children[0];
    Node* college = documents->children[1];
    addFile(college, "Assignment.pdf");
    assert(!notes->isFolder && notes->parent == documents);
    assert(college->children.size() == 1);

    cout << "Inside Documents:\n";
    for (Node* child : documents->children)
    {
        cout << "  " << child->name << '\n';
    }

    // These operations should be rejected.
    cout << "\nChecking invalid operations:\n";
    addFolder(documents, "Notes.txt");
    addFile(documents, "");
    addFile(documents, "A/B");
    addFolder(notes, "Test");
    deleteNode(root);
    assert(documents->children.size() == 2);
    assert(notes->children.empty());
    assert(root->children.size() == 2);

    deleteNode(notes);
    assert(documents->children.size() == 1);
    assert(documents->children[0] == college);

    // Deleting Documents also removes College and Assignment.pdf.
    deleteNode(documents);
    assert(root->children.size() == 1);
    assert(root->children[0] == pictures);
    cout << "\nRemaining folder: " << pictures->name << '\n';

    deleteTree(root);
    cout << "All tests passed.\n";
    return 0;
}
