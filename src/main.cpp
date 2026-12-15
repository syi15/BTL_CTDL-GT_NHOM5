// BTL CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT
// Nhóm 5 - LHP 261AIS120004 - GV: Nguyễn Hữu Tiến
// Chủ đề 5: Mô phỏng lịch sử điều hướng trình duyệt bằng Stack

#include <iostream>
#include <string>
#include "../include/Browser.h"
#include "../include/Tests.h"

using namespace std;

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
