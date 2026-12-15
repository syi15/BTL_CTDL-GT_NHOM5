#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include "Stack.h"

// 3. CÀI ĐẶT STACK BẰNG MẢNG ĐỘNG (DYNAMIC ARRAY) - TV1 phụ trách
class ArrayStack : public Stack {
private:
    Page* data;     // Con trỏ trỏ tới mảng động trên Heap
    int capacity;   // Dung lượng tối đa hiện tại của mảng
    int count;      // Số lượng phần tử đang có trong Stack

    // Nhân đôi dung lượng mảng khi đầy (chi phí O(n), trung bình khấu hao O(1)/lần push)
    void expand();

public:
    ArrayStack(int initCap = 4);
    ArrayStack(const ArrayStack& other);
    ArrayStack& operator=(const ArrayStack& other);
    ~ArrayStack() override;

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

#endif // ARRAY_STACK_H
