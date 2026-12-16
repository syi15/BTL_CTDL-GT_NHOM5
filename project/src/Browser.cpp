#include "../include/Browser.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

void Browser::expandTabs() {
    int newCap = (tabCapacity <= 0) ? 4 : tabCapacity * 2;
    BrowserTab** newTabs = new BrowserTab*[newCap];
    for (int i = 0; i < tabCount; ++i) {
        newTabs[i] = tabs[i];
    }
    delete[] tabs;
    tabs = newTabs;
    tabCapacity = newCap;
}

void Browser::clearAllTabs() {
    for (int i = 0; i < tabCount; ++i) {
        delete tabs[i];
    }
    tabCount = 0;
    activeIndex = -1;
}

Browser::Browser(bool linkedListBackend)
    : tabCount(0), tabCapacity(4), activeIndex(-1), useLinkedList(linkedListBackend) {
    tabs = new BrowserTab*[tabCapacity];
    openNewTab(false); // Mặc định mở sẵn Tab 1 khi khởi động trình duyệt
}

Browser::Browser(const Browser& other)
    : tabCount(other.tabCount),
      tabCapacity(other.tabCapacity),
      activeIndex(other.activeIndex),
      useLinkedList(other.useLinkedList) {
    tabs = new BrowserTab*[tabCapacity];
    for (int i = 0; i < tabCount; ++i) {
        tabs[i] = new BrowserTab(*other.tabs[i]);
    }
}

Browser& Browser::operator=(const Browser& other) {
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

Browser::~Browser() {
    clearAllTabs();
    delete[] tabs;
}

int Browser::getTabCount() const { return tabCount; }
int Browser::getActiveTabNumber() const { return activeIndex + 1; }

BrowserTab& Browser::currentTab() {
    if (tabCount == 0 || activeIndex < 0) {
        openNewTab(false);
    }
    return *tabs[activeIndex];
}

void Browser::openNewTab(bool announce) {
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

bool Browser::switchTab(int tabNumber) {
    int idx = tabNumber - 1;
    if (idx < 0 || idx >= tabCount) {
        cout << "Loi: So thu tu tab khong hop le (chi co tu 1 den " << tabCount << ").\n";
        return false;
    }
    activeIndex = idx;
    cout << "Da chuyen sang Tab " << tabNumber << ": " << tabs[activeIndex]->getSummary() << "\n";
    return true;
}

bool Browser::closeTab(int tabNumber) {
    int idx = tabNumber - 1;
    if (idx < 0 || idx >= tabCount) {
        cout << "Loi: So thu tu tab khong hop le.\n";
        return false;
    }

    delete tabs[idx];
    for (int i = idx; i < tabCount - 1; ++i) {
        tabs[i] = tabs[i + 1];
    }
    --tabCount;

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

void Browser::listTabs() const {
    cout << "\n---------------- DANH SACH CAC TAB DANG MO ----------------\n";
    for (int i = 0; i < tabCount; ++i) {
        cout << (i == activeIndex ? " -> [ACTIVE] " : "             ")
             << "Tab " << (i + 1) << ": " << tabs[i]->getSummary()
             << " (Back: " << tabs[i]->getBackCount()
             << ", Forward: " << tabs[i]->getForwardCount() << ")\n";
    }
    cout << "-----------------------------------------------------------\n\n";
}

bool Browser::saveAllSessions(const string& filename) const {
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

bool Browser::loadAllSessions(const string& filename) {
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
