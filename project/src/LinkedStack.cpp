#include "../include/LinkedStack.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

void LinkedStack::copyFrom(const LinkedStack& other) {
    if (!other.head) return;
    Page* temp = new Page[other.count];
    Node* curr = other.head;
    for (int i = 0; i < other.count; ++i) {
        temp[i] = curr->data;
        curr = curr->next;
    }
    // Đẩy ngược từ đáy lên đỉnh
    for (int i = other.count - 1; i >= 0; --i) {
        push(temp[i]);
    }
    delete[] temp;
}

LinkedStack::LinkedStack() : head(nullptr), count(0) {}

LinkedStack::LinkedStack(const LinkedStack& other) : head(nullptr), count(0) {
    copyFrom(other);
}

LinkedStack& LinkedStack::operator=(const LinkedStack& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

LinkedStack::~LinkedStack() {
    clear();
}

void LinkedStack::push(const Page& page) {
    head = new Node(page, head);
    ++count;
}

void LinkedStack::pop() {
    if (isEmpty()) {
        throw underflow_error("Stack rong, khong the pop!");
    }
    Node* temp = head;
    head = head->next;
    delete temp;    // Giải phóng nút đỉnh ngay khi pop
    --count;
}

Page LinkedStack::top() const {
    if (isEmpty()) {
        throw underflow_error("Stack rong, khong co phan tu dinh!");
    }
    return head->data;
}

bool LinkedStack::isEmpty() const { return head == nullptr; }
int LinkedStack::size() const { return count; }

void LinkedStack::clear() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    count = 0;
}

void LinkedStack::printTopToBottom() const {
    if (isEmpty()) {
        cout << "   (Trong)\n";
        return;
    }
    int step = 1;
    for (Node* curr = head; curr != nullptr; curr = curr->next) {
        cout << "   [" << step++ << "] " << curr->data.title << " (" << curr->data.url << ")\n";
    }
}

void LinkedStack::saveBottomToTop(ostream& out) const {
    out << count << "\n";
    if (count == 0) return;

    // Dùng mảng tạm đảo chiều từ đỉnh->đáy thành đáy->đỉnh khi ghi ra file
    Page* temp = new Page[count];
    Node* curr = head;
    for (int i = 0; i < count; ++i) {
        temp[i] = curr->data;
        curr = curr->next;
    }
    for (int i = count - 1; i >= 0; --i) {
        out << temp[i].url << "\n" << temp[i].title << "\n";
    }
    delete[] temp;
}

void LinkedStack::loadBottomToTop(istream& in) {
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

Stack* LinkedStack::clone() const {
    return new LinkedStack(*this);
}

size_t LinkedStack::getMemoryBytes() const {
    return sizeof(LinkedStack) + static_cast<size_t>(count) * sizeof(Node);
}
