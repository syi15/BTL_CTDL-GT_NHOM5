#include "../include/Tests.h"
#include "../include/ArrayStack.h"
#include "../include/LinkedStack.h"
#include "../include/BrowserTab.h"
#include "../include/Browser.h"
#include <chrono>
#include <iostream>
#include <limits>

using namespace std;

void runTestsAndBenchmark() {
    cout << "\n================ CHAY BO KIEM THU & SO SANH ================\n";

    // Test 1: Phiên rỗng
    cout << "[Test 1] Kiem tra phien rong:\n";
    BrowserTab emptyTab(false);
    emptyTab.back();
    emptyTab.forward();
    emptyTab.refresh();

    // Test 2 & 3: Back rồi mở trang mới (xóa Forward) + mở lại cùng địa chỉ URL
    cout << "\n[Test 2 & 3] Back roi mo trang moi & mo trung dia chi:\n";
    BrowserTab navTab(true);
    navTab.visit("https://google.com", "Google");
    navTab.visit("https://google.com", "Google (trung URL)");
    navTab.visit("https://github.com", "GitHub");
    navTab.visit("https://cplusplus.com", "C++ Reference");
    navTab.back();
    navTab.visit("https://stackoverflow.com", "Stack Overflow");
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

    ArrayStack arrStack(4);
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
