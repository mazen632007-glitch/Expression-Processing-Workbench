#include "BST.h"

TreeNode *treeRoot = NULL;

TreeNode* insertTree(TreeNode *root, HistoryNode *record) {
    if (root == NULL) {
        TreeNode *newNode = new TreeNode;
        newNode->id = record->id;
        newNode->record = record;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (record->id < root->id)
        root->left = insertTree(root->left, record);
    else if (record->id > root->id)
        root->right = insertTree(root->right, record);

    return root;
}

TreeNode* searchTree(TreeNode *root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchTree(root->left, id);
    else
        return searchTree(root->right, id);
}

TreeNode* getSuccessor(TreeNode *curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

TreeNode* deleteTree(TreeNode *root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteTree(root->left, id);
    else if (id > root->id)
        root->right = deleteTree(root->right, id);
    else {
        if (root->left == NULL) {
            TreeNode *temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            TreeNode *temp = root->left;
            delete root;
            return temp;
        }
        TreeNode *succ = getSuccessor(root);
        root->id = succ->id;
        root->record = succ->record;
        root->right = deleteTree(root->right, succ->id);
    }
    return root;
}

void inorderTree(TreeNode *root) {
    if (root == NULL)
        return;
    inorderTree(root->left);
    printRecord(root->record);
    inorderTree(root->right);
}

void preorderTree(TreeNode *root) {
    if (root == NULL)
        return;
    printRecord(root->record);
    preorderTree(root->left);
    preorderTree(root->right);
}

TreeNode* clearTree(TreeNode *root) {
    if (root == NULL)
        return NULL;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    return NULL;
}

bool isIndexEmpty() {
    return treeRoot == NULL;
}

bool containsID(int id) {
    return searchTree(treeRoot, id) != NULL;
}

void addToIndex(HistoryNode *record) {
    if (record == NULL || containsID(record->id)) {
        cout << "Invalid or duplicate ID" << endl;
        return;
    }
    treeRoot = insertTree(treeRoot, record);
}

void removeFromIndex(int id) {
    if (!containsID(id)) {
        cout << "ID not found" << endl;
        return;
    }
    treeRoot = deleteTree(treeRoot, id);
}

HistoryNode* findInIndex(int id) {
    TreeNode *found = searchTree(treeRoot, id);
    if (found == NULL) {
        cout << "ID not found" << endl;
        return NULL;
    }
    return found->record;
}

void showInorder() {
    if (isIndexEmpty())
        cout << "Empty index" << endl;
    else
        inorderTree(treeRoot);
}

void showPreorder() {
    if (isIndexEmpty())
        cout << "Empty index" << endl;
    else
        preorderTree(treeRoot);
}

// Runs this part on its own (see RUN in main.cpp)
void testBST() {
    cout << "--- BST test ---\n";
    int ids[5] = {50, 30, 70, 20, 40};
    for (int i = 0; i < 5; i++) {
        insertHistory(ids[i], "1+1", "", 0);
        addToIndex(searchHistory(ids[i]));
    }
    cout << "Inorder:\n";
    showInorder();
    cout << "Preorder:\n";
    showPreorder();
    cout << "Search ID 40: ";
    printRecord(findInIndex(40));
    removeFromIndex(30);
    cout << "After deleting ID 30:\n";
    showInorder();
    treeRoot = clearTree(treeRoot);
    clearHistory();
}
