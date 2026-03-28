#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

// Iterative reversal - O(n) time, O(1) space
Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr) {
        Node* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// Recursive reversal - O(n) time, O(n) space (call stack)
Node* reverseListRecursive(Node* head) {
    if (!head || !head->next) return head;
    Node* newHead = reverseListRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}

// Helper: build a linked list from a vector
Node* buildList(const std::vector<int>& vals) {
    if (vals.empty()) return nullptr;
    Node* head = new Node(vals[0]);
    Node* curr = head;
    for (size_t i = 1; i < vals.size(); ++i) {
        curr->next = new Node(vals[i]);
        curr = curr->next;
    }
    return head;
}

// Helper: collect list values into a vector
std::vector<int> toVector(Node* head) {
    std::vector<int> result;
    while (head) {
        result.push_back(head->val);
        head = head->next;
    }
    return result;
}

// Helper: free all nodes
void freeList(Node* head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// --- Test cases ---

void testEmpty() {
    Node* result = reverseList(nullptr);
    assert(result == nullptr);
    result = reverseListRecursive(nullptr);
    assert(result == nullptr);
    std::cout << "PASS: testEmpty\n";
}

void testSingleNode() {
    Node* list = buildList({42});
    Node* result = reverseList(list);
    assert(toVector(result) == std::vector<int>{42});
    freeList(result);

    list = buildList({42});
    result = reverseListRecursive(list);
    assert(toVector(result) == std::vector<int>{42});
    freeList(result);

    std::cout << "PASS: testSingleNode\n";
}

void testTwoNodes() {
    Node* list = buildList({1, 2});
    Node* result = reverseList(list);
    assert(toVector(result) == (std::vector<int>{2, 1}));
    freeList(result);

    list = buildList({1, 2});
    result = reverseListRecursive(list);
    assert(toVector(result) == (std::vector<int>{2, 1}));
    freeList(result);

    std::cout << "PASS: testTwoNodes\n";
}

void testMultipleNodes() {
    Node* list = buildList({1, 2, 3, 4, 5});
    Node* result = reverseList(list);
    assert(toVector(result) == (std::vector<int>{5, 4, 3, 2, 1}));
    freeList(result);

    list = buildList({1, 2, 3, 4, 5});
    result = reverseListRecursive(list);
    assert(toVector(result) == (std::vector<int>{5, 4, 3, 2, 1}));
    freeList(result);

    std::cout << "PASS: testMultipleNodes\n";
}

void testAlreadyReversed() {
    Node* list = buildList({5, 4, 3, 2, 1});
    Node* result = reverseList(list);
    assert(toVector(result) == (std::vector<int>{1, 2, 3, 4, 5}));
    freeList(result);

    list = buildList({5, 4, 3, 2, 1});
    result = reverseListRecursive(list);
    assert(toVector(result) == (std::vector<int>{1, 2, 3, 4, 5}));
    freeList(result);

    std::cout << "PASS: testAlreadyReversed\n";
}

void testDuplicateValues() {
    Node* list = buildList({1, 1, 2, 2, 3});
    Node* result = reverseList(list);
    assert(toVector(result) == (std::vector<int>{3, 2, 2, 1, 1}));
    freeList(result);

    list = buildList({1, 1, 2, 2, 3});
    result = reverseListRecursive(list);
    assert(toVector(result) == (std::vector<int>{3, 2, 2, 1, 1}));
    freeList(result);

    std::cout << "PASS: testDuplicateValues\n";
}

void testNegativeValues() {
    Node* list = buildList({-3, -2, -1, 0, 1});
    Node* result = reverseList(list);
    assert(toVector(result) == (std::vector<int>{1, 0, -1, -2, -3}));
    freeList(result);

    list = buildList({-3, -2, -1, 0, 1});
    result = reverseListRecursive(list);
    assert(toVector(result) == (std::vector<int>{1, 0, -1, -2, -3}));
    freeList(result);

    std::cout << "PASS: testNegativeValues\n";
}

int main() {
    testEmpty();
    testSingleNode();
    testTwoNodes();
    testMultipleNodes();
    testAlreadyReversed();
    testDuplicateValues();
    testNegativeValues();
    std::cout << "\nAll tests passed!\n";
    return 0;
}
