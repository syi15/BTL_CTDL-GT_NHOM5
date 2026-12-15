#include "../include/ArrayStack.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

void ArrayStack::expand() {
    int newCapacity = (capacity <= 0) ? 4 : capacity * 2;
    Page* newData = new Page[newCapacity];
    for (int i = 0; i < count; ++i) {
        newData[i] = data[i];
    }
    delete[] data;      // Giải phóng vùng nhớ mảng cũ tránh rò rỉ bộ nhớ
    data = newData;
    capacity = newCapacity;
}

ArrayStack::ArrayStack(int initCap) : capacity(initCap), count(0) {
    data = new Page[capacity];
}

ArrayStack::ArrayStack(const ArrayStack& other) : capacity(other.capacity), count(other.count) {
    data = new Page[capacity];
    for (int i = 0; i < count; ++i) {
        data[i] = other.data[i];
    }
}

ArrayStack& ArrayStack::operator=(const ArrayStack& other) {
    if (this != &other) {
        delete[] data;
        capacity = other.capacity;
        count = other.count;
        data = new Page[capacity];
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

ArrayStack::~ArrayStack() {
    delete[] data;
}

void ArrayStack::push(const Page& page) {
    if (count == capacity) {
        expand();
    }
    data[count++] = page;
}

void ArrayStack::pop() {
    if (isEmpty()) {
        throw underflow_error("Stack is empty. Cannot pop. (Stack rong, khong the pop!)");
    }
    --count;
}

Page ArrayStack::top() const {
    if (isEmpty()) {
        throw underflow_error("Stack is empty. Cannot retrieve top. (Stack rong, khong co phan tu dinh!)");
    }
    return data[count - 1];
}

bool ArrayStack::isEmpty() const { return count == 0; }
int ArrayStack::size() const { return count; }
void ArrayStack::clear() { count = 0; }

void ArrayStack::printTopToBottom() const {
    if (isEmpty()) {
        cout << "   (Trong)\n";
        return;
    }
    int step = 1;
    for (int i = count - 1; i >= 0; --i) {
        cout << "   [" << step++ << "] " << data[i].title << " (" << data[i].url << ")\n";
    }
}

void ArrayStack::saveBottomToTop(ostream& out) const {
    out << count << "\n";
    for (int i = 0; i < count; ++i) {
        out << data[i].url << "\n" << data[i].title << "\n";
    }
}

void ArrayStack::loadBottomToTop(istream& in) {
    int n = 0;
    if (!(in >> n)) return;
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    clear();
    for (int i = 0; i < n; ++i) {
        string u, t;
        getline(in, u);
        getline(in, t);
        push(Page(u, t));
    }
}

Stack* ArrayStack::clone() const {
    return new ArrayStack(*this);
}

size_t ArrayStack::getMemoryBytes() const {
    return sizeof(ArrayStack) + static_cast<size_t>(capacity) * sizeof(Page);
}
