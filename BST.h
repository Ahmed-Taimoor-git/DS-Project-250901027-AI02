struct TreeNode {
    Match data;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* root = NULL;
int treeCount = 0;

// Insert node
TreeNode* insertNode(TreeNode* node, Match match) {
    if (node == NULL) {
        TreeNode* newNode = new TreeNode;

        newNode->data = match;
        newNode->left = NULL;
        newNode->right = NULL;

        treeCount++;

        return newNode;
    }

    if (match.id < node->data.id) {
        node->left = insertNode(node->left, match);
    }
    else if (match.id > node->data.id) {
        node->right = insertNode(node->right, match);
    }

    return node;
}

// Insert match
void insertBST(Match match) {
    root = insertNode(root, match);
}

// Generate BST from sorted match records
void generateBST(Match* source, int start, int end) {
    if (start > end) {
        return;
    }

    int mid = start + (end - start) / 2;

    insertBST(source[mid]);

    generateBST(source, start, mid - 1);
    generateBST(source, mid + 1, end);
}

// Search match
TreeNode* searchBST(int id) {
    TreeNode* temp = root;

    while (temp != NULL) {
        if (id == temp->data.id) {
            return temp;
        }

        if (id < temp->data.id) {
            temp = temp->left;
        }
        else {
            temp = temp->right;
        }
    }

    return NULL;
}

// Display match
void displayBST(int id) {
    TreeNode* temp = searchBST(id);

    if (temp == NULL) {
        cout << "Match not found!" << endl;
        return;
    }

    cout << "Match ID: " << temp->data.id << endl;

    cout << temp->data.team1 << " "
         << temp->data.score1 << " - "
         << temp->data.score2 << " "
         << temp->data.team2 << endl;

    cout << "Year: " << temp->data.year << endl;
}

// Find minimum node
TreeNode* findMin(TreeNode* node) {
    while (node->left != NULL) {
        node = node->left;
    }

    return node;
}

// Delete node
TreeNode* deleteNode(TreeNode* node, int id) {
    if (node == NULL) {
        return NULL;
    }

    if (id < node->data.id) {
        node->left = deleteNode(node->left, id);
    }
    else if (id > node->data.id) {
        node->right = deleteNode(node->right, id);
    }
    else {
        if (node->left == NULL) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == NULL) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* temp = findMin(node->right);

        node->data = temp->data;

        node->right = deleteNode(node->right,
                                 temp->data.id);
    }

    return node;
}

// Delete match
void deleteBST(int id, bool showMessage = true) {
    if (searchBST(id) == NULL) {
        cout << "Match not found!" << endl;
        return;
    }

    root = deleteNode(root, id);

    treeCount--;

    if (showMessage)
    cout << "Match deleted successfully!" << endl;
}

// Update match
void updateBST(int id, int s1, int s2,
               bool showMessage = true) {
    TreeNode* temp = searchBST(id);

    if (temp == NULL) {
        cout << "Match not found!" << endl;
        return;
    }

    temp->data.score1 = s1;
    temp->data.score2 = s2;

    if (showMessage)
    cout << "Match updated successfully!" << endl;
}

// Free tree memory
void clearTree(TreeNode* node) {
    if (node == NULL) {
        return;
    }

    clearTree(node->left);
    clearTree(node->right);

    delete node;
}

void clearBST() {
    clearTree(root);

    root = NULL;
    treeCount = 0;
}