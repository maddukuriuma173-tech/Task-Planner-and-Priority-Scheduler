
#include "BST.h"
#include <iostream>

using namespace std;

// Compare tasks by deadline, then by task ID
static bool comesBefore(const Task& a, const Task& b) {
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }

    return a.taskID < b.taskID;
}

BST::BST() {
    root = nullptr;
}

BST::~BST() {
    destroyTree(root);
}

BST::TreeNode* BST::insertHelper(TreeNode* node, const Task& task) {
    if (node == nullptr) {
        return new TreeNode(task);
    }

    if (comesBefore(task, node->data)) {
        node->left = insertHelper(node->left, task);
    } else {
        node->right = insertHelper(node->right, task);
    }

    return node;
}

bool BST::insertTask(const Task& task) {
    if (task.status != TaskStatus::PENDING) {
        return false;
    }

    if (searchTask(task.taskID) != nullptr) {
        return false;
    }

    root = insertHelper(root, task);
    return true;
}

BST::TreeNode* BST::searchHelper(
    TreeNode* node,
    const string& id
) const {
    if (node == nullptr) {
        return nullptr;
    }

    if (node->data.taskID == id) {
        return node;
    }

    TreeNode* found = searchHelper(node->left, id);

    if (found != nullptr) {
        return found;
    }

    return searchHelper(node->right, id);
}

Task* BST::searchTask(const string& id) const {
    TreeNode* found = searchHelper(root, id);

    if (found == nullptr) {
        return nullptr;
    }

    return &(found->data);
}

BST::TreeNode* BST::findMin(TreeNode* node) const {
    if (node == nullptr) {
        return nullptr;
    }

    while (node->left != nullptr) {
        node = node->left;
    }

    return node;
}

BST::TreeNode* BST::deleteHelper(
    TreeNode* node,
    const string& id
) {
    if (node == nullptr) {
        return nullptr;
    }

    if (node->data.taskID == id) {

        // Case 1: No left child
        if (node->left == nullptr) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }

        // Case 2: No right child
        if (node->right == nullptr) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        // Case 3: Two children
        TreeNode* successor = findMin(node->right);

        node->data = successor->data;

        node->right = deleteHelper(
            node->right,
            successor->data.taskID
        );

        return node;
    }

    node->left = deleteHelper(node->left, id);
    node->right = deleteHelper(node->right, id);

    return node;
}

bool BST::deleteTask(const string& id) {
    if (searchTask(id) == nullptr) {
        return false;
    }

    root = deleteHelper(root, id);
    return true;
}

void BST::inorderHelper(TreeNode* node) const {
    if (node == nullptr) {
        return;
    }

    inorderHelper(node->left);

    cout << "ID: " << node->data.taskID
         << " | Title: " << node->data.title
         << " | Deadline: " << node->data.deadline
         << " | Priority: "
         << static_cast<int>(node->data.priority)
         << endl;

    inorderHelper(node->right);
}

void BST::inorderTraversal() const {
    cout << "\n--- INORDER TRAVERSAL (Deadline Order) ---\n";

    inorderHelper(root);
}

void BST::preorderHelper(TreeNode* node) const {
    if (node == nullptr) {
        return;
    }

    cout << node->data.taskID << " ";

    preorderHelper(node->left);
    preorderHelper(node->right);
}

void BST::preorderTraversal() const {
    cout << "\n--- PREORDER TRAVERSAL ---\n";

    preorderHelper(root);
    cout << endl;
}

void BST::postorderHelper(TreeNode* node) const {
    if (node == nullptr) {
        return;
    }

    postorderHelper(node->left);
    postorderHelper(node->right);

    cout << node->data.taskID << " ";
}

void BST::postorderTraversal() const {
    cout << "\n--- POSTORDER TRAVERSAL ---\n";

    postorderHelper(root);
    cout << endl;
}

bool BST::validateHelper(
    TreeNode* node,
    const Task* minTask,
    const Task* maxTask
) const {
    if (node == nullptr) {
        return true;
    }

    if (minTask != nullptr &&
        !comesBefore(*minTask, node->data)) {
        return false;
    }

    if (maxTask != nullptr &&
        !comesBefore(node->data, *maxTask)) {
        return false;
    }

    return validateHelper(
        node->left,
        minTask,
        &node->data
    ) &&
    validateHelper(
        node->right,
        &node->data,
        maxTask
    );
}

bool BST::validateBST() const {
    return validateHelper(root, nullptr, nullptr);
}

void BST::overdueHelper(
    TreeNode* node,
    const string& currentDate,
    int& count
) const {
    if (node == nullptr) {
        return;
    }

    overdueHelper(node->left, currentDate, count);

    if (node->data.status == TaskStatus::PENDING &&
        node->data.deadline < currentDate) {

        cout << "ID: " << node->data.taskID
             << " | Title: " << node->data.title
             << " | Deadline: " << node->data.deadline
             << endl;

        count++;
    }

    overdueHelper(node->right, currentDate, count);
}

void BST::displayOverdueTasks(const string& currentDate) const {
    cout << "\n--- OVERDUE TASKS ---\n";

    int count = 0;

    overdueHelper(root, currentDate, count);

    if (count == 0) {
        cout << "No overdue tasks found.\n";
    }

    cout << "Total overdue tasks: " << count << endl;
}

int BST::countNodes(TreeNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    return 1 +
           countNodes(node->left) +
           countNodes(node->right);
}

int BST::getTotalTasks() const {
    return countNodes(root);
}

void BST::destroyTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }

    destroyTree(node->left);
    destroyTree(node->right);

    delete node;
}
