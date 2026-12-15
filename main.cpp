// BTL CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT
// Nhóm 5 - LHP 261AIS120004 - GV: Nguyễn Hữu Tiến - 100931
// Chủ đề 5: Mô phỏng lịch sử điều hướng trình duyệt bằng Stack

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <limits>
#include <chrono>

using namespace std;

// 1. ĐỐI TƯỢNG DỮ LIỆU TRANG WEB (PAGE)
struct Page {
    string url;     // Địa chỉ trang web
    string title;   // Tiêu đề trang web

    Page(const string& u = "", const string& t = "") : url(u), title(t) {}
};

// 2. LỚP CƠ SỞ TRỪU TƯỢNG CHO STACK (ÁP DỤNG TÍNH ĐA HÌNH)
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
    virtual void saveBottomToTop(ostream& out) const = 0;
    virtual void loadBottomToTop(istream& in) = 0;
    virtual Stack* clone() const = 0;
    virtual size_t getMemoryBytes() const = 0; // Ước tính bộ nhớ sử dụng để so sánh thuật toán
};

// 3. CÀI ĐẶT STACK BẰNG MẢNG ĐỘNG (DYNAMIC ARRAY)
class ArrayStack : public Stack {
private:
    Page* data;     // Con trỏ trỏ tới mảng động trên Heap
    int capacity;   // Dung lượng tối đa hiện tại của mảng
    int count;      // Số lượng phần tử đang có trong Stack

    // Nhân đôi dung lượng mảng khi đầy (chi phí O(n), trung bình khấu hao O(1)/lần push)
    void expand() {
        int newCapacity = (capacity <= 0) ? 4 : capacity * 2;
        Page* newData = new Page[newCapacity];
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        delete[] data;      // Giải phóng vùng nhớ mảng cũ tránh rò rỉ bộ nhớ
        data = newData;
        capacity = newCapacity;
    }

public:
    ArrayStack(int initCap = 4) : capacity(initCap), count(0) {
        data = new Page[capacity];
    }

    // Rule of Three: Hàm tạo sao chép sâu (Deep Copy)
    ArrayStack(const ArrayStack& other) : capacity(other.capacity), count(other.count) {
        data = new Page[capacity];
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }

    // Rule of Three: Toán tử gán sao chép sâu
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

    // Rule of Three: Hàm hủy giải phóng mảng động
    ~ArrayStack() override {
        delete[] data;
    }

    void push(const Page& page) override {
        if (count == capacity) {
            expand();
        }
        data[count++] = page;
    }

    void pop() override {
        // Kiểm tra isEmpty() (thay vì !isEmpty()) và giảm count
        if (isEmpty()) {
            throw underflow_error("Stack is empty. Cannot pop. (Stack rong, khong the pop!)");
        }
        --count;
    }

    Page top() const override {
        if (isEmpty()) {
            throw underflow_error("Stack is empty. Cannot retrieve top. (Stack rong, khong co phan tu dinh!)");
        }
        return data[count - 1];
    }

    bool isEmpty() const override { return count == 0; }
    int size() const override { return count; }
    void clear() override { count = 0; }

    // Duyệt từ đỉnh (count - 1) xuống đáy (0) để in mà không làm thay đổi Stack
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

    // Ghi từ đáy (0) lên đỉnh (count - 1) để khi nạp lại bằng push() giữ đúng thứ tự ban đầu
    void saveBottomToTop(ostream& out) const override {
        out << count << "\n";
        for (int i = 0; i < count; ++i) {
            out << data[i].url << "\n" << data[i].title << "\n";
        }
    }

    void loadBottomToTop(istream& in) override {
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

    Stack* clone() const override {
        return new ArrayStack(*this);
    }

    size_t getMemoryBytes() const override {
        return sizeof(ArrayStack) + static_cast<size_t>(capacity) * sizeof(Page);
    }
};

// 4. CÀI ĐẶT STACK BẰNG DANH SÁCH LIÊN KẾT ĐƠN (SINGLY LINKED LIST)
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
    void copyFrom(const LinkedStack& other) {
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
        delete temp;    // Giải phóng nút đỉnh ngay khi pop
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

    // Thu hồi toàn bộ các nút đang cấp phát động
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

    void loadBottomToTop(istream& in) override {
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

    Stack* clone() const override {
        return new LinkedStack(*this);
    }

    size_t getMemoryBytes() const override {
        return sizeof(LinkedStack) + static_cast<size_t>(count) * sizeof(Node);
    }
};

// 5. LỚP MÔ PHỎNG MỘT TAB TRÌNH DUYỆT 
class BrowserTab {
private:
    Page currentPage;       // Trang hiện tại lưu tách biệt khỏi 2 Stack
    bool hasCurrent;        // Cờ đánh dấu tab đã có trang hay đang rỗng
    Stack* backStack;       // Ngăn xếp lịch sử quay lại
    Stack* forwardStack;    // Ngăn xếp lịch sử tiến tới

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

    // Chức năng 1: Mở trang mới (mở lại cùng URL vẫn tính là lần truy cập mới)
    void visit(const string& url, const string& title) {
        if (hasCurrent) {
            backStack->push(currentPage);
        }
        currentPage = Page(url, title);
        hasCurrent = true;
        forwardStack->clear(); // Mở nhánh mới thì xóa toàn bộ lịch sử Forward
        cout << "Da mo: " << title << " [" << url << "]\n";
    }

    // Chức năng 2: Quay lại 1 bước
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

    // Chức năng 3: Tiến tới 1 bước (đối xứng với Back)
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

    // Chức năng 4a: Quay lại k bước (dừng khi chạm đáy lịch sử và báo số bước thực tế)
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

    // Chức năng 4b: Tiến tới k bước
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

    // Chức năng 5: Tải lại trang hiện tại (không làm thay đổi 2 Stack)
    void refresh() const {
        if (!hasCurrent) {
            cout << "Tab dang rong, chua co trang de tai lai.\n";
            return;
        }
        cout << "Dang tai lai trang: " << currentPage.title << " [" << currentPage.url << "] ... Hoan tat!\n";
    }

    // Chức năng 6: Hiển thị trang hiện tại và lịch sử hai hướng
    void display(int tabNumber = -1) const {
        cout << "\n================ TRANG THAI TRINH DUYET";
        if (tabNumber > 0) cout << " [TAB " << tabNumber << "]";
        cout << " ================\n";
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
        cout << "==============================================================\n\n";
    }

    // Chức năng 7: Lưu và nạp phiên làm việc qua luồng stream (dùng chung cho cả 1 tab và nhiều tab)
    void saveToStream(ostream& out) const {
        out << (hasCurrent ? 1 : 0) << "\n";
        if (hasCurrent) {
            out << currentPage.url << "\n" << currentPage.title << "\n";
        }
        backStack->saveBottomToTop(out);
        forwardStack->saveBottomToTop(out);
    }

    bool loadFromStream(istream& in) {
        int flag = 0;
        if (!(in >> flag)) return false;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        // Giải phóng dữ liệu cũ trước khi khôi phục phiên mới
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
        return true;
    }

    bool saveSession(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "Loi: Khong the mo tep de ghi!\n";
            return false;
        }
        saveToStream(out);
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
        if (!loadFromStream(in)) {
            cout << "Loi: Dinh dang tep khong hop le!\n";
            return false;
        }
        in.close();
        cout << "Da khoi phuc phien lam viec tu '" << filename << "'.\n";
        return true;
    }

    // Các hàm lấy thông tin tóm tắt phục vụ quản lý nhiều tab
    string getSummary() const {
        if (!hasCurrent) return "Tab moi (Trong)";
        return currentPage.title + " [" + currentPage.url + "]";
    }
    int getBackCount() const { return backStack->size(); }
    int getForwardCount() const { return forwardStack->size(); }
};

// 6. PHẦN MỞ RỘNG: QUẢN LÝ NHIỀU TAB ĐỘC LẬP
class Browser {
private:
    BrowserTab** tabs;      // Mảng động lưu danh sách con trỏ các tab độc lập
    int tabCount;           // Số lượng tab hiện đang mở
    int tabCapacity;        // Dung lượng tối đa hiện tại của mảng tabs
    int activeIndex;        // Chỉ số (0-based) của tab đang được người dùng chọn
    bool useLinkedList;     // Cấu trúc Stack nền tảng (false: ArrayStack, true: LinkedStack)

    // Mở rộng mảng quản lý tab (chỉ sao chép con trỏ 8 byte nên chi phí rất thấp)
    void expandTabs() {
        int newCap = (tabCapacity <= 0) ? 4 : tabCapacity * 2;
        BrowserTab** newTabs = new BrowserTab*[newCap];
        for (int i = 0; i < tabCount; ++i) {
            newTabs[i] = tabs[i];
        }
        delete[] tabs;
        tabs = newTabs;
        tabCapacity = newCap;
    }

    void clearAllTabs() {
        for (int i = 0; i < tabCount; ++i) {
            delete tabs[i];
        }
        tabCount = 0;
        activeIndex = -1;
    }

public:
    Browser(bool linkedListBackend = false)
        : tabCount(0), tabCapacity(4), activeIndex(-1), useLinkedList(linkedListBackend) {
        tabs = new BrowserTab*[tabCapacity];
        openNewTab(false); // Mặc định mở sẵn Tab 1 khi khởi động trình duyệt
    }

    // Rule of Three cho lớp Browser
    Browser(const Browser& other)
        : tabCount(other.tabCount),
          tabCapacity(other.tabCapacity),
          activeIndex(other.activeIndex),
          useLinkedList(other.useLinkedList) {
        tabs = new BrowserTab*[tabCapacity];
        for (int i = 0; i < tabCount; ++i) {
            tabs[i] = new BrowserTab(*other.tabs[i]);
        }
    }

    Browser& operator=(const Browser& other) {
        if (this != &other) {
            clearAllTabs();
            delete[] tabs;

            tabCount = other.tabCount;
            tabCapacity = other.tabCapacity;
            activeIndex = other.activeIndex;
            useLinkedList = other.useLinkedList;

            tabs = new BrowserTab*[tabCapacity];
            for (int i = 0; i < tabCount; ++i) {
                tabs[i] = new BrowserTab(*other.tabs[i]);
            }
        }
        return *this;
    }

    ~Browser() {
        clearAllTabs();
        delete[] tabs;
    }

    int getTabCount() const { return tabCount; }
    int getActiveTabNumber() const { return activeIndex + 1; }

    // Trả về tham chiếu tới tab đang kích hoạt hiện tại
    BrowserTab& currentTab() {
        if (tabCount == 0 || activeIndex < 0) {
            openNewTab(false);
        }
        return *tabs[activeIndex];
    }

    // Mở thêm một tab mới độc lập và chuyển sang tab đó
    void openNewTab(bool announce = true) {
        if (tabCount == tabCapacity) {
            expandTabs();
        }
        tabs[tabCount] = new BrowserTab(useLinkedList);
        activeIndex = tabCount;
        ++tabCount;
        if (announce) {
            cout << "Da mo Tab " << tabCount << " (dang kich hoat).\n";
        }
    }

    // Chuyển đổi qua lại giữa các tab theo số thứ tự (tính từ 1)
    bool switchTab(int tabNumber) {
        int idx = tabNumber - 1;
        if (idx < 0 || idx >= tabCount) {
            cout << "Loi: So thu tu tab khong hop le (chi co tu 1 den " << tabCount << ").\n";
            return false;
        }
        activeIndex = idx;
        cout << "Da chuyen sang Tab " << tabNumber << ": " << tabs[activeIndex]->getSummary() << "\n";
        return true;
    }

    // Đóng tab theo số thứ tự và giải phóng bộ nhớ của tab đó
    bool closeTab(int tabNumber) {
        int idx = tabNumber - 1;
        if (idx < 0 || idx >= tabCount) {
            cout << "Loi: So thu tu tab khong hop le.\n";
            return false;
        }

        delete tabs[idx]; // Giải phóng tab bị đóng
        for (int i = idx; i < tabCount - 1; ++i) {
            tabs[i] = tabs[i + 1];
        }
        --tabCount;

        // Nếu đóng tab cuối cùng thì tự động mở 1 tab trống mới giống trình duyệt thật
        if (tabCount == 0) {
            cout << "Da dong Tab " << tabNumber << ". Trinh duyet tu dong mo Tab 1 moi.\n";
            openNewTab(false);
        } else {
            if (activeIndex >= tabCount) {
                activeIndex = tabCount - 1;
            } else if (idx < activeIndex) {
                --activeIndex;
            }
            cout << "Da dong Tab " << tabNumber << ". Tab dang kich hoat: Tab "
                 << (activeIndex + 1) << " (" << tabs[activeIndex]->getSummary() << ")\n";
        }
        return true;
    }

    // Hiển thị danh sách tất cả các tab đang mở
    void listTabs() const {
        cout << "\n---------------- DANH SACH CAC TAB DANG MO ----------------\n";
        for (int i = 0; i < tabCount; ++i) {
            cout << (i == activeIndex ? " -> [ACTIVE] " : "             ")
                 << "Tab " << (i + 1) << ": " << tabs[i]->getSummary()
                 << " (Back: " << tabs[i]->getBackCount()
                 << ", Forward: " << tabs[i]->getForwardCount() << ")\n";
        }
        cout << "-----------------------------------------------------------\n\n";
    }

    // Lưu toàn bộ phiên làm việc của tất cả các tab ra tệp
    bool saveAllSessions(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "Loi: Khong the mo tep '" << filename << "' de ghi!\n";
            return false;
        }
        out << tabCount << " " << activeIndex << "\n";
        for (int i = 0; i < tabCount; ++i) {
            tabs[i]->saveToStream(out);
        }
        out.close();
        cout << "Da luu toan bo phien (" << tabCount << " tab) vao '" << filename << "'.\n";
        return true;
    }

    // Khôi phục toàn bộ phiên làm việc của tất cả các tab từ tệp
    bool loadAllSessions(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            cout << "Loi: Khong tim thay tep '" << filename << "'!\n";
            return false;
        }
        int savedCount = 0, savedActive = 0;
        if (!(in >> savedCount >> savedActive) || savedCount <= 0) {
            cout << "Loi: Dinh dang tep phien khong hop le!\n";
            return false;
        }
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        clearAllTabs();
        for (int i = 0; i < savedCount; ++i) {
            if (tabCount == tabCapacity) expandTabs();
            BrowserTab* loadedTab = new BrowserTab(useLinkedList);
            if (!loadedTab->loadFromStream(in)) {
                delete loadedTab;
                cout << "Loi: Du lieu tab thu " << (i + 1) << " bi hong!\n";
                if (tabCount == 0) openNewTab(false);
                return false;
            }
            tabs[tabCount++] = loadedTab;
        }
        activeIndex = (savedActive >= 0 && savedActive < tabCount) ? savedActive : 0;
        in.close();
        cout << "Da khoi phuc " << tabCount << " tab tu '" << filename
             << "' (Tab dang mo: Tab " << (activeIndex + 1) << ").\n";
        return true;
    }
};

// 7. BỘ KIỂM THỬ TỰ ĐỘNG & SO SÁNH CHI PHÍ THỜI GIAN / BỘ NHỚ 2 LOẠI STACK (THÊM)
void runTestsAndBenchmark() {
    cout << "\n================ CHAY BO KIEM THU & SO SANH ================\n";

    // Test 1: Phiên rỗng (không lỗi con trỏ hay truy cập phần tử rỗng)
    cout << "[Test 1] Kiem tra phien rong:\n";
    BrowserTab emptyTab(false);
    emptyTab.back();
    emptyTab.forward();
    emptyTab.refresh();

    // Test 2 & 3: Back rồi mở trang mới (xóa Forward) + mở lại cùng địa chỉ URL
    cout << "\n[Test 2 & 3] Back roi mo trang moi & mo trung dia chi:\n";
    BrowserTab navTab(true);
    navTab.visit("https://google.com", "Google");
    navTab.visit("https://google.com", "Google (trung URL)"); // Vẫn ghi nhận lần truy cập mới
    navTab.visit("https://github.com", "GitHub");
    navTab.visit("https://cplusplus.com", "C++ Reference");
    navTab.back(); // Lùi về GitHub -> Forward đang chứa C++ Reference
    navTab.visit("https://stackoverflow.com", "Stack Overflow"); // Phải xóa sạch Forward
    navTab.display();

    // Test 4: Quay lại k bước vượt quá giới hạn lịch sử hiện có
    cout << "[Test 4] Dieu huong k = 10 buoc vuot qua lich su hien co:\n";
    navTab.backSteps(10);

    // Test 5: Quản lý nhiều tab độc lập & Lưu / Khôi phục phiên
    cout << "\n[Test 5] Quan ly nhieu tab doc lap & Luu/Khoi phuc phien:\n";
    Browser testBrowser(false);
    testBrowser.currentTab().visit("https://thanglong.edu.vn", "Dai hoc Thang Long");
    testBrowser.currentTab().visit("https://elearning.thanglong.edu.vn", "E-learning TLU");
    testBrowser.openNewTab();
    testBrowser.currentTab().visit("https://leetcode.com", "LeetCode");
    testBrowser.listTabs();
    testBrowser.saveAllSessions("auto_test_session.txt");

    Browser restoredBrowser(true);
    restoredBrowser.loadAllSessions("auto_test_session.txt");
    restoredBrowser.listTabs();

    // Benchmark: So sánh tốc độ thực thi và dung lượng bộ nhớ với N = 100,000 phần tử
    const int N = 100000;
    cout << "\n[Benchmark] So sanh chi phi thoi gian & bo nho voi N = " << N << " phan tu:\n";

    ArrayStack arrStack(4); // Khởi tạo capacity = 4 để kiểm tra quá trình expand() nhiều lần
    auto startArr = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        arrStack.push(Page("https://example.com/" + to_string(i), "Page " + to_string(i)));
    }
    size_t arrPeakMem = arrStack.getMemoryBytes();
    for (int i = 0; i < N; ++i) {
        arrStack.pop();
    }
    auto endArr = chrono::high_resolution_clock::now();
    double arrMs = chrono::duration<double, milli>(endArr - startArr).count();

    LinkedStack lnkStack;
    auto startLnk = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        lnkStack.push(Page("https://example.com/" + to_string(i), "Page " + to_string(i)));
    }
    size_t lnkPeakMem = lnkStack.getMemoryBytes();
    for (int i = 0; i < N; ++i) {
        lnkStack.pop();
    }
    auto endLnk = chrono::high_resolution_clock::now();
    double lnkMs = chrono::duration<double, milli>(endLnk - startLnk).count();

    cout << " - Mang dong (ArrayStack)        : " << arrMs << " ms | Bo nho dinh: ~"
         << (arrPeakMem / 1024) << " KB\n";
    cout << " - Danh sach lien ket (LinkedStack): " << lnkMs << " ms | Bo nho dinh: ~"
         << (lnkPeakMem / 1024) << " KB\n";
    cout << "============================================================\n\n";
}

// Hàm nhập số nguyên an toàn, tránh trôi lệnh getline() hoặc lặp vô hạn khi nhập sai kiểu
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Gia tri khong hop le, vui long nhap so nguyen!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// 8. HÀM MAIN GIAO DIỆN MENU TƯƠNG TÁC
int main() {
    cout << "MENU LICH SU DIEU HUONG TRINH DUYET ===\n";
    cout << "Chon cau truc du lieu cai dat Stack:\n";
    cout << "  1. Mang dong \n";
    cout << "  2. Danh sach lien ket don \n";

    int backendChoice = 0;
    while (backendChoice != 1 && backendChoice != 2) {
        backendChoice = readInt("Lua chon cua ban (1 hoac 2): ");
    }

    bool useLinkedList = (backendChoice == 2);
    Browser browser(useLinkedList);
    cout << "\nKhoi tao trinh duyet thanh cong voi "
         << (useLinkedList ? "Danh sach lien ket don" : "Mang dong") << "!\n";

    while (true) {
        cout << "\n--- MENU DIEU HUONG [Tab dang mo: Tab " << browser.getActiveTabNumber()
             << "/" << browser.getTabCount() << "] ---\n";
        cout << "  1. Mo trang web moi (Visit)\n";
        cout << "  2. Quay lai 1 buoc (Back)\n";
        cout << "  3. Tien toi 1 buoc (Forward)\n";
        cout << "  4. Quay lai k buoc (Back k)\n";
        cout << "  5. Tien toi k buoc (Forward k)\n";
        cout << "  6. Tai lai trang hien tai (Refresh)\n";
        cout << "  7. Hien thi lich su tab hien tai (Display)\n";
        cout << "  8. Luu phien lam viec (Save Session)\n";
        cout << "  9. Nap phien lam viec (Load Session)\n";
        cout << " --- QUAN LY NHIEU TAB (MO RONG) ---\n";
        cout << " 10. Mo tab moi (New Tab)\n";
        cout << " 11. Chuyen sang tab khac (Switch Tab)\n";
        cout << " 12. Dong tab (Close Tab)\n";
        cout << " 13. Hien thi danh sach tat ca cac tab (List Tabs)\n";
        cout << " --- KIEM THU & THOAT ---\n";
        cout << " 14. Chay bo kiem thu tu dong & So sanh hieu nang 2 loai Stack\n";
        cout << "  0. Thoat chuong trinh\n";

        int choice = readInt("Nhap chuc nang: ");
        if (choice == 0) {
            cout << "Da thoat chuong trinh va giai phong toan bo bo nho.\n";
            break;
        }

        switch (choice) {
            case 1: {
                string url, title;
                cout << "Nhap dia chi URL: ";
                getline(cin, url);
                cout << "Nhap tieu de trang: ";
                getline(cin, title);
                browser.currentTab().visit(url, title);
                break;
            }
            case 2:
                browser.currentTab().back();
                break;
            case 3:
                browser.currentTab().forward();
                break;
            case 4: {
                int k = readInt("Nhap so buoc k muon quay lai: ");
                browser.currentTab().backSteps(k);
                break;
            }
            case 5: {
                int k = readInt("Nhap so buoc k muon tien toi: ");
                browser.currentTab().forwardSteps(k);
                break;
            }
            case 6:
                browser.currentTab().refresh();
                break;
            case 7:
                browser.currentTab().display(browser.getActiveTabNumber());
                break;
            case 8: {
                string filename;
                cout << "Nhap ten tep luu phien (VD: session.txt): ";
                getline(cin, filename);
                browser.saveAllSessions(filename);
                break;
            }
            case 9: {
                string filename;
                cout << "Nhap ten tep can khoi phuc (VD: session.txt): ";
                getline(cin, filename);
                browser.loadAllSessions(filename);
                break;
            }
            case 10:
                browser.openNewTab();
                break;
            case 11: {
                browser.listTabs();
                int tabNum = readInt("Nhap so thu tu tab muon chuyen den: ");
                browser.switchTab(tabNum);
                break;
            }
            case 12: {
                browser.listTabs();
                int tabNum = readInt("Nhap so thu tu tab muon dong: ");
                browser.closeTab(tabNum);
                break;
            }
            case 13:
                browser.listTabs();
                break;
            case 14:
                runTestsAndBenchmark();
                break;
            default:
                cout << "Chuc nang khong ton tai, vui long chon lai!\n";
                break;
        }
    }

    return 0;
}
