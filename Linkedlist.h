struct Node {
    Match data;
    Node* next;
};

Node* head = NULL;
Node* tail = NULL;
int listCount = 0;

// Insert match
void insertList(Match match) {
    Node* newNode = new Node;

    newNode->data = match;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }

    listCount++;
}

// Generate linked list
void generateList(Match* source, int count) {
    for (int i = 0; i < count; i++) {
        insertList(source[i]);
    }
}

// Search match
Node* searchList(int id) {
    Node* temp = head;

    while (temp != NULL) {
        if (temp->data.id == id) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

// Display match
void displayList(int id) {
    Node* temp = searchList(id);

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

// Delete match
void deleteList(int id, bool showMessage = true) {
    Node* temp = head;
    Node* prev = NULL;

    while (temp != NULL && temp->data.id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Match not found!" << endl;
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    }
    else {
        prev->next = temp->next;
    }

    if (temp == tail) {
        tail = prev;
    }

    delete temp;
    listCount--;

    if (showMessage)
    cout << "Match deleted successfully!" << endl;
}

// Update match
void updateList(int id, int s1, int s2,
                bool showMessage = true) {
    Node* temp = searchList(id);

    if (temp == NULL) {
        cout << "Match not found!" << endl;
        return;
    }

    temp->data.score1 = s1;
    temp->data.score2 = s2;

    if (showMessage)
    cout << "Match updated successfully!" << endl;
}

// Free memory
void clearList() {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = NULL;
    listCount = 0;
}