#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    // Build singly circular linked list with values 1..n
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 1; i <= n; ++i) {
        Node* node = new Node{ i, nullptr };
        if (!head) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    // Close the circle
    tail->next = head;

    // Eliminate every m-th node and print its value
    Node* prev = tail;   // prev tracks the node before current
    Node* cur = head;    // current node

    int remaining = n;
    while (remaining > 0) {
        // Move (m-1) steps so that cur points to the m-th node
        for (int i = 1; i < m; ++i) {
            prev = cur;
            cur = cur->next;
        }
        // cur is the node to remove
        cout << cur->val << '\n';

        if (cur == prev) {
            // Only one node left
            delete cur;
            head = nullptr;
            tail = nullptr;
            cur = nullptr;
            prev = nullptr;
            remaining = 0;
            break;
        }

        // Remove cur from the circle
        prev->next = cur->next;
        if (cur == head) head = cur->next;
        if (cur == tail) tail = prev;
        Node* nextCur = cur->next;
        delete cur;
        cur = nextCur;
        --remaining;
    }

    return 0;
}
