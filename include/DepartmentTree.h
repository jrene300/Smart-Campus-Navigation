/* DepartmentTree.h: Declares the general tree that stores the academic department hierarchy. Each node can have any number of children.
    Author: Ronnie Tienda
*/
#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H
#include <string>
#include <vector>

// one department in the tree. Children are kept in insertion order.
struct DepartmentNode
{
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;
    explicit DepartmentNode(const std::string& n, DepartmentNode* p = nullptr)
        : name(n), parent(p) {}
};

class DepartmentTree
{
public:    //Results of trying to add a department.
    enum AddResult { ADD_OK, ADD_DUPLICATE, ADD_UNKNOWN_PARENT };

    DepartmentTree() : root_(nullptr), count_(0)
    {

    }
    ~DepartmentTree();
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    bool empty() const    // True if the has no departments.
    {
        return root_ == nullptr;
    }

    std::size_t size() const    // Number of departments in the tree
    {
        return count_;    
    }

    DepartmentNode* find(const std::string& name) const;    //Finds a department by name; nullptr if not found

    AddResult add(const std::string& name, const std::string& parentName);    //Adds a department, empty tree becomes the root, ParentName is ignored, otherwise parentName already exist.

    void search(const std::string& name) const;    //Print name, parent, child count, and depth of a department
    void displayHierarchy() const;    // Prints tree, one department per line, and 4 spaces per depth level.
    void preorder() const;    // Print the 3 traversals as a single sequence (no indentation).
    void postorder() const;
    void levelOrder() const;
    void statistics() const;    // Print total departments, leaf count, and tree height.

private:
    static void destroy(DepartmentNode* n);
    static void printHierarchy(const DepartmentNode* n, int depth);
    static void collectPre(const DepartmentNode* n, std::vector<std::string>& out);
    static void collectPost(const DepartmentNode* n, std::vector<std::string>& out);
    static void stats(const DepartmentNode* n, int depth, int& leaves, int& height);
    static void printSequence(const std::vector<std::string>& seq);

    DepartmentNode* root_;
    std::size_t count_;
};
#endif
