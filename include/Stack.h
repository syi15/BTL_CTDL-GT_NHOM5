#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <istream>
#include <ostream>
#include "Page.h"

// 2. LỚP CƠ SỞ TRỪU TƯỢNG CHO STACK (ÁP DỤNG TÍNH ĐA HÌNH) - TV1 phụ trách
class Stack {
public:
    virtual ~Stack() {}

    // Các thao tác cơ bản của cấu trúc dữ liệu Ngăn xếp (LIFO)
    virtual void push(const Page& page) = 0;
    virtual void pop() = 0;
    virtual Page top() const = 0;
    virtual bool isEmpty() const = 0;
    virtual int size() const = 0;
    virtual void clear() = 0;

    // Các phương thức hỗ trợ hiển thị, lưu/nạp phiên và sao chép mà không làm mất dữ liệu Stack
    virtual void printTopToBottom() const = 0;
    virtual void saveBottomToTop(std::ostream& out) const = 0;
    virtual void loadBottomToTop(std::istream& in) = 0;
    virtual Stack* clone() const = 0;
    virtual std::size_t getMemoryBytes() const = 0; // Ước tính bộ nhớ sử dụng để so sánh thuật toán
};

#endif // STACK_H
