#ifndef BROWSER_TAB_H
#define BROWSER_TAB_H

#include <istream>
#include <ostream>
#include <string>
#include "Page.h"
#include "Stack.h"

// 5. LỚP MÔ PHỎNG MỘT TAB TRÌNH DUYỆT - TV2 phụ trách
class BrowserTab {
private:
    Page currentPage;       // Trang hiện tại lưu tách biệt khỏi 2 Stack
    bool hasCurrent;        // Cờ đánh dấu tab đã có trang hay đang rỗng
    Stack* backStack;       // Ngăn xếp lịch sử quay lại
    Stack* forwardStack;    // Ngăn xếp lịch sử tiến tới

public:
    BrowserTab(bool useLinkedList = false);
    BrowserTab(const BrowserTab& other);
    BrowserTab& operator=(const BrowserTab& other);
    ~BrowserTab();

    // Các chức năng bắt buộc (1 - 7)
    void visit(const std::string& url, const std::string& title);
    bool back();
    bool forward();
    int backSteps(int k);
    int forwardSteps(int k);
    void refresh() const;
    void display(int tabNumber = -1) const;

    void saveToStream(std::ostream& out) const;
    bool loadFromStream(std::istream& in);
    bool saveSession(const std::string& filename) const;
    bool loadSession(const std::string& filename);

    // Các hàm lấy thông tin tóm tắt phục vụ quản lý nhiều tab
    std::string getSummary() const;
    int getBackCount() const;
    int getForwardCount() const;
};

#endif // BROWSER_TAB_H
