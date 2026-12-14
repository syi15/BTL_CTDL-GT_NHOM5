//BTL CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT
//Nhóm 5 - LHP 261AIS120004 - GV: Nguyễn Hữu Tiến - 100931
//Chủ đề 5:  Mô phỏng lịch sử điều hướng trình duyệt bằng Stack
 
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

//. Struct Page được mô tả bằng một cấu trúc dữ liệu có hai thuộc tính: url và title.
struct Page{
    string url;
    string title;

    Page(const string& u = "", const string& t = "") : url(u), title(t) {}
};

//. Lớp cơ sở cho Stack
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

//LỚP mô phỏng 1 tab trình duyệt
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

    // 1. Mở trang mới
    void visit(const string& url, const string& title) {
        if (hasCurrent) {
            backStack->push(currentPage);
        }
        currentPage = Page(url, title);
        hasCurrent = true;
        forwardStack->clear();
        cout << "Da mo: " << title << " [" << url << "]\n";
    }

    // 2. Quay lại 1 bước
    bool back() {
        if (!hasCurrent || backStack->isEmpty()) {
            cout << "Khong the quay lai (lich su Back trong).\n";
            return false;
        }
        forwardStack->push(currentPage);
        currentPage = backStack->top();
        backStack->pop();
        cout << "Quay lai: " << currentPage.title << " [" << currentPage.url << "]\n";
        return true;
    }

    // 3. Tiến tới 1 bước
    bool forward() {
        if (!hasCurrent || forwardStack->isEmpty()) {
            cout << "Khong the tien toi (lich su Forward trong).\n";
            return false;
        }
        backStack->push(currentPage);
        currentPage = forwardStack->top();
        forwardStack->pop();
        cout << "Tien toi: " << currentPage.title << " [" << currentPage.url << "]\n";
        return true;
    }

    // 4. Quay lại hoặc tiến tới k bước
    int backSteps(int k) {
        if (k <= 0) {
            cout << "So buoc k phai lon hon 0.\n";
            return 0;
        }
        int steps = 0;
        while (steps < k && !backStack->isEmpty()) {
            forwardStack->push(currentPage);
            currentPage = backStack->top();
            backStack->pop();
            ++steps;
        }
        if (steps == 0) {
            cout << "Khong the quay lai (da o trang dau tien).\n";
        } else {
            cout << "Da quay lai " << steps << "/" << k << " buoc. Trang hien tai: "
                 << currentPage.title << " [" << currentPage.url << "]\n";
        }
        return steps;
    }

    int forwardSteps(int k) {
        if (k <= 0) {
            cout << "So buoc k phai lon hon 0.\n";
            return 0;
        }
        int steps = 0;
        while (steps < k && !forwardStack->isEmpty()) {
            backStack->push(currentPage);
            currentPage = forwardStack->top();
            forwardStack->pop();
            ++steps;
        }
        if (steps == 0) {
            cout << "Khong the tien toi (da o trang moi nhat).\n";
        } else {
            cout << "Da tien toi " << steps << "/" << k << " buoc. Trang hien tai: "
                 << currentPage.title << " [" << currentPage.url << "]\n";
        }
        return steps;
    }

    // 5. Tải lại trang hiện tại
    void refresh() const {
        if (!hasCurrent) {
            cout << "Tab dang rong, chua co trang de tai lai.\n";
            return;
        }
        cout << "Dang tai lai trang: " << currentPage.title << " [" << currentPage.url << "] ... Hoan tat!\n";
    }

    // 6. Hiển thị trạng thái hiện tại và lịch sử hai hướng
    void display() const {
        cout << "\n================ TRANG THAI TRINH DUYET ================\n";
        cout << "Trang hien tai: ";
        if (hasCurrent) {
            cout << currentPage.title << " (" << currentPage.url << ")\n";
        } else {
            cout << "(Tab rong)\n";
        }
        cout << "Lich su Quay lai (Back - gan nhat truoc):\n";
        backStack->printTopToBottom();
        cout << "Lich su Tien toi (Forward - ke tiep truoc):\n";
        forwardStack->printTopToBottom();
        cout << "========================================================\n\n";
    }

    // 7. Lưu và nạp phiên làm việc
    bool saveSession(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "Loi: Khong the mo tep de ghi!\n";
            return false;
        }
        out << (hasCurrent ? 1 : 0) << "\n";
        if (hasCurrent) {
            out << currentPage.url << "\n" << currentPage.title << "\n";
        }
        backStack->saveBottomToTop(out);
        forwardStack->saveBottomToTop(out);
        out.close();
        cout << "Da luu phien lam viec vao '" << filename << "'.\n";
        return true;
    }

    bool loadSession(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            cout << "Loi: Khong tim thay tep '" << filename << "'!\n";
            return false;
        }
        int flag = 0;
        if (!(in >> flag)) {
            cout << "Loi: Dinh dang tep khong hop le!\n";
            return false;
        }
        in.ignore();

        // Giải phóng phiên cũ trước khi nạp phiên mới
        hasCurrent = false;
        backStack->clear();
        forwardStack->clear();

        if (flag == 1) {
            string u, t;
            getline(in, u);
            getline(in, t);
            currentPage = Page(u, t);
            hasCurrent = true;
        }
        backStack->loadBottomToTop(in);
        forwardStack->loadBottomToTop(in);
        in.close();
        cout << "Da khoi phuc phien lam viec tu '" << filename << "'.\n";
        return true;
    }
};







int main(){
    cout << "COLLEEN ON TOP" << endl;
}




