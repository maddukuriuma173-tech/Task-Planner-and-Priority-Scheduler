
#ifndef BST_H
#define BST_H

#include "Task.h"
#include <string>

class BST {
private:
    struct TreeNode {
        Task data;
        TreeNode* left;
        TreeNode* right;

        TreeNode(const Task& task) {
            data = task;
            left = nullptr;
            right = nullptr;
        }
    };

    TreeNode* root;

    TreeNode* insertHelper(TreeNode* node, const Task& task);
    TreeNode* searchHelper(TreeNode* node, const std::string& id) const;
    TreeNode* deleteHelper(TreeNode* node, const std::string& id);
    TreeNode* findMin(TreeNode* node) const;

    void inorderHelper(TreeNode* node) const;
    void preorderHelper(TreeNode* node) const;
    void postorderHelper(TreeNode* node) const;

    bool validateHelper(
        TreeNode* node,
        const Task* minTask,
        const Task* maxTask
    ) const;

    void overdueHelper(
        TreeNode* node,
        const std::string& currentDate,
        int& count
    ) const;

    void destroyTree(TreeNode* node);
    int countNodes(TreeNode* node) const;

public:
    BST();
    ~BST();

    bool insertTask(const Task& task);
    Task* searchTask(const std::string& id) const;
    bool deleteTask(const std::string& id);

    void inorderTraversal() const;
    void preorderTraversal() const;
    void postorderTraversal() const;

    bool validateBST() const;
    void displayOverdueTasks(const std::string& currentDate) const;

    int getTotalTasks() const;
};

#endif
