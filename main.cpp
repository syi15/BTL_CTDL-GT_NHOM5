//BTL CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT
//Nhóm 5 - LHP 261AIS120004 - GV: Nguyễn Hữu Tiến - 100931
//Chủ đề 5:  Mô phỏng lịch sử điều hướng trình duyệt bằng Stack

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

//1. Struct Page được mô tả bằng một cấu trúc dữ liệu có hai thuộc tính: url và title.
struct Page{
    string url;
    string title;

    Page(const string& u = "", const string& t = "") : url(u), title(t) {}
};

//2. Lớp cơ sở cho Stack
class Stack {
public:
    virtual ~Stack() {}

    virtual void push(const Page& page) = 0;
    virtual void pop() = 0;
    virtual Page top() const = 0;
    virtual bool isEmpty() const = 0;
    virtual int size() const = 0;
    virtual void clear() = 0;

    //Hỗ trợ hiển thị, lưu trữ và nạp phiên mà không làm mất dữ liệu Stack
    virtual void printTopToBottom() const = 0;
    virtual void saveBottomToTop(ostream& out) const = 0;
    virtual void loadBottomToTop(istream& in) = 0;
    virtual Stack* clone() const = 0;
};

//YC thuật toán 1: Cài đặt STACK bằng MẢNG ĐỘNG (Dynamic Array)
class ArrayStack : public Stack {
    private:
        Page* data;
        int capacity;
        int count;

        void expand() {
            int newCapacity = (capacity == 0) ? 4 : capacity * 2;
            Page* newData = new Page[newCapacity];
            for (int i = 0; i < count ; ++i){
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
    public:
    ArrayStack(int initCap = 4) : capacity(initCap), count(0) {
        data = new Page[capacity];
}
    ArrayStack(const ArrayStack& other) : capacity(other.capacity), count(other.count) {
        data = new Page[capacity];
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }
    ArrayStack& operator=(const ArrayStack& other) {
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
    ~ArrayStack(){
        delete[] data;
    }
    void push(const Page& page) override {
        if (count == capacity) {
            expand();
        }
        data[count++] = page;
    }
    void pop() override {
        if (!isEmpty()){
            throw underflow_error("Stack is empty. Cannot pop. (Stack rong, khong the pop!)");
        }
    }
    Page top() const override {
        if (isEmpty()) {
            throw underflow_error("Stack is empty. Cannot retrieve top.(Stack rong, khong co phan tu dinh!)");
        }
        return data[count - 1];
    }

    bool isEmpty() const override { return count == 0; }
    int size() const override { return count; }
    void clear() override { count = 0; }

    void printTopToBottom() const override {
        if (isEmpty()) {
            cout << "   (Trong)\n";
            return;
        }
        int step = 1;
        for (int i = count - 1; i >= 0; --i) {
            cout << "   [" << step++ << "] " << data[i].title << " (" << data[i].url << ")\n";
        }
    }
    void saveBottomToTop(ostream& out) const override {
        out << count << "\n";
        for (int i = 0; i < count; ++i) {
            out << data[i].url << "\n" << data[i].title << "\n";
        }
    }
    void loadBottomToTop(istream& in) override {
        int n = 0;
        if (!(in >> n)) return;
        in.ignore();
        clear();
        for (int i = 0; i < n; ++i) {
            string u, t;
            getline(in, u);
            getline(in, t);
            push(Page(u, t));
        }
    }

    Stack* clone() const override {
        return new ArrayStack(*this);
    }
};

//STACK BẰNG DANH SÁCH LIÊN KẾT ĐƠN
class LinkedStack : public Stack {
private:
    struct Node {
        Page data;
        Node* next;
        Node(const Page& p, Node* n = nullptr) : data(p), next(n) {}
    };

    Node* head;
    int count;

    void copyFrom(const LinkedStack& other) {
        if (!other.head) return;
        Page* temp = new Page[other.count];
        Node* curr = other.head;
        for (int i = 0; i < other.count; ++i) {
            temp[i] = curr->data;
            curr = curr->next;
        }
        for (int i = other.count - 1; i >= 0; --i) {
            push(temp[i]);
        }
        delete[] temp;
    }

public:
    LinkedStack() : head(nullptr), count(0) {}

    LinkedStack(const LinkedStack& other) : head(nullptr), count(0) {
        copyFrom(other);
    }

    LinkedStack& operator=(const LinkedStack& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~LinkedStack() override {
        clear();
    }

    void push(const Page& page) override {
        head = new Node(page, head);
        ++count;
    }

    void pop() override {
        if (isEmpty()) {
            throw underflow_error("Stack rong, khong the pop!");
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        --count;
    }

    Page top() const override {
        if (isEmpty()) {
            throw underflow_error("Stack rong, khong co phan tu dinh!");
        }
        return head->data;
    }

    bool isEmpty() const override { return head == nullptr; }
    int size() const override { return count; }

    void clear() override {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    void printTopToBottom() const override {
        if (isEmpty()) {
            cout << "   (Trong)\n";
            return;
        }
        int step = 1;
        for (Node* curr = head; curr != nullptr; curr = curr->next) {
            cout << "   [" << step++ << "] " << curr->data.title << " (" << curr->data.url << ")\n";
        }
    }

    void saveBottomToTop(ostream& out) const override {
        out << count << "\n";
        if (count == 0) return;

        // Dùng mảng tạm để ghi từ đáy lên đỉnh, đảm bảo khôi phục đúng thứ tự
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

    void loadBottomToTop(istream& in) override {
        int n = 0;
        if (!(in >> n)) return;
        in.ignore();
        clear();
        for (int i = 0; i < n; ++i) {
            string u, t;
            getline(in, u);
            getline(in, t);
            push(Page(u, t));
        }
    }

    Stack* clone() const override {
        return new LinkedStack(*this);
    }
};

// LỚP mô phỏng 1 tab trình duyệt
class BrowserTab {
private:
    Page currentPage;
    bool hasCurrent;
    Stack* backStack;
    Stack* forwardStack;

public:
    BrowserTab(bool useLinkedList = false) : hasCurrent(false) {
        if (useLinkedList) {
            backStack = new LinkedStack();
            forwardStack = new LinkedStack();
        } else {
            backStack = new ArrayStack();
            forwardStack = new ArrayStack();
        }
    }

    BrowserTab(const BrowserTab& other)
        : currentPage(other.currentPage),
          hasCurrent(other.hasCurrent),
          backStack(other.backStack->clone()),
          forwardStack(other.forwardStack->clone()) {}

    BrowserTab& operator=(const BrowserTab& other) {
        if (this != &other) {
            delete backStack;
            delete forwardStack;
            currentPage = other.currentPage;
            hasCurrent = other.hasCurrent;
            backStack = other.backStack->clone();
            forwardStack = other.forwardStack->clone();
        }
        return *this;
    }

    ~BrowserTab() {
        delete backStack;
        delete forwardStack;
    }
};

int main(){
    cout << "COLLEEN ON TOP" << endl;
}




