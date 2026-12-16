#include "../include/BrowserTab.h"
#include "../include/ArrayStack.h"
#include "../include/LinkedStack.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

BrowserTab::BrowserTab(bool useLinkedList) : hasCurrent(false) {
    if (useLinkedList) {
        backStack = new LinkedStack();
        forwardStack = new LinkedStack();
    } else {
        backStack = new ArrayStack();
        forwardStack = new ArrayStack();
    }
}

BrowserTab::BrowserTab(const BrowserTab& other)
    : currentPage(other.currentPage),
      hasCurrent(other.hasCurrent),
      backStack(other.backStack->clone()),
      forwardStack(other.forwardStack->clone()) {}

BrowserTab& BrowserTab::operator=(const BrowserTab& other) {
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

BrowserTab::~BrowserTab() {
    delete backStack;
    delete forwardStack;
}

void BrowserTab::visit(const string& url, const string& title) {
    if (hasCurrent) {
        backStack->push(currentPage);
    }
    currentPage = Page(url, title);
    hasCurrent = true;
    forwardStack->clear(); // Mở nhánh mới thì xóa toàn bộ lịch sử Forward
    cout << "Da mo: " << title << " [" << url << "]\n";
}

bool BrowserTab::back() {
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

bool BrowserTab::forward() {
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

int BrowserTab::backSteps(int k) {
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

int BrowserTab::forwardSteps(int k) {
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

void BrowserTab::refresh() const {
    if (!hasCurrent) {
        cout << "Tab dang rong, chua co trang de tai lai.\n";
        return;
    }
    cout << "Dang tai lai trang: " << currentPage.title << " [" << currentPage.url << "] ... Hoan tat!\n";
}

void BrowserTab::display(int tabNumber) const {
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

void BrowserTab::saveToStream(ostream& out) const {
    out << (hasCurrent ? 1 : 0) << "\n";
    if (hasCurrent) {
        out << currentPage.url << "\n" << currentPage.title << "\n";
    }
    backStack->saveBottomToTop(out);
    forwardStack->saveBottomToTop(out);
}

bool BrowserTab::loadFromStream(istream& in) {
    int flag = 0;
    if (!(in >> flag)) return false;
    in.ignore(numeric_limits<streamsize>::max(), '\n');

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

bool BrowserTab::saveSession(const string& filename) const {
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

bool BrowserTab::loadSession(const string& filename) {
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

string BrowserTab::getSummary() const {
    if (!hasCurrent) return "Tab moi (Trong)";
    return currentPage.title + " [" + currentPage.url + "]";
}

int BrowserTab::getBackCount() const { return backStack->size(); }
int BrowserTab::getForwardCount() const { return forwardStack->size(); }
