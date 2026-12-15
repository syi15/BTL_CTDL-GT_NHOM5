#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include "Stack.h"

// 4. CÀI ĐẶT STACK BẰNG DANH SÁCH LIÊN KẾT ĐƠN (SINGLY LINKED LIST) - TV1 phụ trách
class LinkedStack : public Stack {
private:
    struct Node {
        Page data;
        Node* next;
        Node(const Page& p, Node* n = nullptr) : data(p), next(n) {}
    };

    Node* head;     // Con trỏ đỉnh Stack (thêm/xóa tại head đều tốn O(1))
    int count;

    // Hàm hỗ trợ sao chép toàn bộ danh sách liên kết giữ nguyên thứ tự
    void copyFrom(const LinkedStack& other);

public:
    LinkedStack();
    LinkedStack(const LinkedStack& other);
    LinkedStack& operator=(const LinkedStack& other);
    ~LinkedStack() override;

    void push(const Page& page) override;
    void pop() override;
    Page top() const override;
    bool isEmpty() const override;
    int size() const override;
    void clear() override;

    void printTopToBottom() const override;
    void saveBottomToTop(std::ostream& out) const override;
    void loadBottomToTop(std::istream& in) override;
    Stack* clone() const override;
    std::size_t getMemoryBytes() const override;
};

#endif // LINKED_STACK_H
