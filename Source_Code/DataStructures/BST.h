#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include <cctype>
#include "LinkedList.h"
using namespace std;

struct TreeNode {
    int id;
    HistoryNode *record;
    TreeNode *left;
    TreeNode *right;
};

extern TreeNode *treeRoot;

TreeNode* insertTree(TreeNode *root, HistoryNode *record);
TreeNode* searchTree(TreeNode *root, int id);
TreeNode* getSuccessor(TreeNode *curr);
TreeNode* deleteTree(TreeNode *root, int id);
void inorderTree(TreeNode *root);
void preorderTree(TreeNode *root);
TreeNode* clearTree(TreeNode *root);
bool isIndexEmpty();
bool containsID(int id);
void addToIndex(HistoryNode *record);
void removeFromIndex(int id);
HistoryNode* findInIndex(int id);
void showInorder();
void showPreorder();

void testBST();

#endif
