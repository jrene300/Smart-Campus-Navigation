#include "DepartmentTree.h"    // DepartmentTree.cpp: Implements the general department tree: add, search, hierarchy display, preorder/postorder/level-order traversals, and statistics.
#include <iostream>            //Author: Ronnie Tienda
#include <queue>
#include "Utilities.h"

using namespace std;

// Destructor: frees ever node in the tree
DepartmentTree::~DepartmentTree()
{ destroy(root_); }

//Delete a node and all of its descendants (postOrder).
void DepartmentTree::destroy(DepartmentNode* n)
{
    if (!n) return;
    for (size_t i = 0; i < n->children.size(); ++i) destroy(n->children[i]);
    delete n;
}
// Find a department by name, ignoring case and outer whitespace, uses a queue (BFS) and returns nullptr if not found.
DepartmentNode* DepartmentTree::find(const string& name) const
{
    if (!root_) return nullptr;
    string key = utilities::trim(name);
    queue<DepartmentNode*> q;
    q.push(root_);
    while (!q.empty())
        {
        DepartmentNode* n = q.front(); q.pop();
        if (utilities::equalsIgnoreCase(n->name, key)) return n;
        for (size_t i = 0; i < n->children.size(); ++i) q.push(n->children[i]);
    }
    return nullptr;
}

// Adds a department and checks empty name, duplicates name, then parent.
// If tree empty the nre department becomes the root and the parent name is ignored.
//Tree is unchanged on an error.
DepartmentTree::AddResult DepartmentTree::add(const string& name, const string& parentName) {
    string nm = utilities::trim(name);
    if (find(nm)) return ADD_DUPLICATE;
    if (!root_) { root_ = new DepartmentNode(nm); ++count_; return ADD_OK; }
    DepartmentNode* p = find(parentName);
    if (!p) return ADD_UNKNOWN_PARENT;
    p->children.push_back(new DepartmentNode(nm, p));
    ++count_;
    return ADD_OK;
}

// Print name, parent ("None" for the root). direct child count and depth.
void DepartmentTree::search(const string& name) const
{
    DepartmentNode* n = find(name);
    if (!n)
        {
        cout << "Department not found: " << utilities::trim(name) << endl; return;
    }
    int depth = 0;
    for (DepartmentNode* p = n->parent; p; p = p->parent) ++depth;
    cout << "Name: " << n->name << endl
              << "Parent: " << (n->parent ? n->parent->name : "None") << endl
              << "Direct children: " << n->children.size() << endl
              << "Depth: " << depth << endl;
}

// Print one nonde indented 4 spaces per depth, the its children (preorder).
void DepartmentTree::printHierarchy(const DepartmentNode* n, int depth)
{
    cout << string(depth * 4, ' ') << n->name << endl;
    for (size_t i = 0; i < n->children.size(); ++i) printHierarchy(n->children[i], depth + 1);
}
// Show the indented hierarchy, or a message if the tree is empty.
void DepartmentTree::displayHierarchy() const
{
    if (!root_)
        {
        cout << "No departments are loaded." << endl; return;
    }
    printHierarchy(root_, 0);
}
// Collect names in preorder (node, then children left to right).
void DepartmentTree::collectPre(const DepartmentNode* n, vector<string>& out)
{
    out.push_back(n->name);
    for (size_t i = 0; i < n->children.size(); ++i) collectPre(n->children[i], out);
}
// Collect names in postorder 
void DepartmentTree::collectPost(const DepartmentNode* n, vector<string>& out) {
    for (size_t i = 0; i < n->children.size(); ++i) collectPost(n->children[i], out);
    out.push_back(n->name);
}

// Prints a list of names on one line separated by " -> ".
void DepartmentTree::printSequence(const vector<string>& seq)
{
    for (size_t i = 0; i < seq.size(); ++i) cout << (i ? " -> " : "") << seq[i];
    cout << endl;
}
// Preorder traversal printed as one sequence.
void DepartmentTree::preorder() const
{
    if (!root_)
        {
        cout << "No departments are loaded." << endl; return;
    }
    vector<string> seq;
    collectPre(root_, seq);
    printSequence(seq);
}
// Postorder traversal printed as one sequence.
void DepartmentTree::postorder() const
{
    if (!root_)
        {
        cout << "No departments are loaded." << endl; return;
    }
    vector<string> seq;
    collectPost(root_, seq);
    printSequence(seq);
}
//Lvl-order traversal using a queue, siblings in insertion order.
void DepartmentTree::levelOrder() const
{
    if (!root_)
        {
        cout << "No departments are loaded." << endl; return;
    }
    vector<string> seq;
    queue<const DepartmentNode*> q;
    q.push(root_);
    while (!q.empty())
        {
        const DepartmentNode* n = q.front(); q.pop();
        seq.push_back(n->name);
        for (size_t i = 0; i < n->children.size(); ++i) q.push(n->children[i]);
    }
    printSequence(seq);
}
// Recursively count leaves and tracks the maximum depth
void DepartmentTree::stats(const DepartmentNode* n, int depth, int& leaves, int& height)
{
    if (depth > height) height = depth;
    if (n->children.empty()) ++leaves;
    for (size_t i = 0; i < n->children.size(); ++i) stats(n->children[i], depth + 1, leaves, height);
}
// Print total departments, leaf departments, and tree heights.
// An empty tree prints 0 and N/A for the height.
void DepartmentTree::statistics() const
{
    if (!root_)
        {
        cout << "No departments are loaded." << endl << "Total departments: 0" << endl
                     << "Leaf departments: 0" << endl << "Tree height: N/A" << endl;
        return;
    }
    int leaves = 0, height = 0;
    stats(root_, 0, leaves, height);
    cout << "Total departments: " << count_ << endl << "Leaf departments: " << leaves
              << endl << "Tree height: " << height << endl;
}
