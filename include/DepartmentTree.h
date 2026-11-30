#ifndef DEPARTMENT_TREE_H
#define DEPARTMENT_TREE_H

#include <string>
#include <vector>

struct DepartmentNode {
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;

    explicit DepartmentNode(const std::string& deptName)
        : name(deptName), parent(nullptr) {}
};

class DepartmentTree {
public:
    DepartmentTree();
    ~DepartmentTree();

    void loadFromFile(const std::string& path, int& accepted, int& rejected);

    bool addDepartment(const std::string& name, const std::string& parentName,
                       std::string& reason);

    bool isEmpty() const;
    int size() const;

    const DepartmentNode* find(const std::string& name) const;

    int depthOf(const DepartmentNode* node) const;

    void displaySearchResult(const std::string& name) const;

    void displayHierarchy() const;

    std::vector<std::string> preorderList() const;
    void displayPreorder() const;

    std::vector<std::string> postorderList() const;
    void displayPostorder() const;
    std::vector<std::string> levelOrderList() const;
    void displayLevelOrder() const;

    void displayStatistics() const;

private:
    DepartmentNode* root;
    int count;

    DepartmentNode* findNode(const std::string& name) const;
    void attach(DepartmentNode* parent, const std::string& name);
    void destroy(DepartmentNode* node);
    void preorderCollect(const DepartmentNode* node, std::vector<std::string>& out) const;
    void printIndented(const DepartmentNode* node, int depth) const;
    void postorderCollect(const DepartmentNode* node, std::vector<std::string>& out) const;
    int countLeaves(const DepartmentNode* node) const;
    int heightOf(const DepartmentNode* node) const;

    DepartmentTree(const DepartmentTree&);
    DepartmentTree& operator=(const DepartmentTree&);
};

#endif
