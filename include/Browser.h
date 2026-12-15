#ifndef BROWSER_H
#define BROWSER_H

#include <string>
#include "BrowserTab.h"

// 6. PHẦN MỞ RỘNG: QUẢN LÝ NHIỀU TAB ĐỘC LẬP - TV2 phụ trách
class Browser {
private:
    BrowserTab** tabs;      // Mảng động lưu danh sách con trỏ các tab độc lập
    int tabCount;           // Số lượng tab hiện đang mở
    int tabCapacity;        // Dung lượng tối đa hiện tại của mảng tabs
    int activeIndex;        // Chỉ số (0-based) của tab đang được người dùng chọn
    bool useLinkedList;     // Cấu trúc Stack nền tảng (false: ArrayStack, true: LinkedStack)

    void expandTabs();
    void clearAllTabs();

public:
    Browser(bool linkedListBackend = false);
    Browser(const Browser& other);
    Browser& operator=(const Browser& other);
    ~Browser();

    int getTabCount() const;
    int getActiveTabNumber() const;
    BrowserTab& currentTab();

    void openNewTab(bool announce = true);
    bool switchTab(int tabNumber);
    bool closeTab(int tabNumber);
    void listTabs() const;

    bool saveAllSessions(const std::string& filename) const;
    bool loadAllSessions(const std::string& filename);
};

#endif // BROWSER_H
