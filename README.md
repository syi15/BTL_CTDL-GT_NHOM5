# Mô Phỏng Lịch Sử Điều Hướng Trình Duyệt Bằng Stack

> **Bài tập lớn môn Cấu trúc dữ liệu và Giải thuật**  
> **Trường Đại học Thăng Long – Khoa Công nghệ Thông tin**  
> **Lớp học phần:** `261AIS120004` | **Nhóm thực hiện:** Nhóm 5 | **Giảng viên hướng dẫn:** Nguyễn Hữu Tiến

---

## 1. Giới thiệu đề tài

Dự án triển khai **Đề 05**: xây dựng chương trình C++ mô phỏng cơ chế lịch sử điều hướng trình duyệt web bằng **Ngăn xếp (Stack – LIFO)** do nhóm **tự cài đặt hoàn toàn** (không sử dụng `std::stack` trong thư viện chuẩn).

Mỗi tab trình duyệt (`BrowserTab`) được mô hình hóa bằng:
- **`currentPage`** (`Page`): lưu riêng trang hiện tại (`url`, `title`), tách biệt khỏi hai ngăn xếp.
- **`backStack`** (`Stack*`): lưu lịch sử các trang có thể quay lại (đỉnh là trang gần nhất).
- **`forwardStack`** (`Stack*`): lưu lịch sử các trang có thể tiến tới sau khi đã quay lại.

Chương trình hỗ trợ chọn linh hoạt 2 cách cài đặt cấu trúc dữ liệu Stack lúc chạy thông qua tính đa hình OOP:
1. **`ArrayStack`** – Cài đặt bằng mảng động (`Page* data`), tự động nhân đôi dung lượng (`expand()`).
2. **`LinkedStack`** – Cài đặt bằng danh sách liên kết đơn (`Node* head`), cấp phát và thu hồi từng nút động.

---

## 2. Cơ sở lý thuyết áp dụng

| Kiến thức áp dụng vào dự án |
|---|
| **C++ & Lập trình hướng đối tượng (OOP):** Con trỏ, cấp phát/giải phóng vùng nhớ Heap (`new`, `delete`, `delete[]`), kế thừa & đa hình (`Stack*`), **Rule of Three** (sao chép sâu), File I/O (`<fstream>`) và ngoại lệ (`std::underflow_error`). |
| **Phân tích độ phức tạp thuật toán:** Ký hiệu tiệm cận Big-O (`O(1)`, `O(1)` khấu hao, `O(n)`) và thực nghiệm đo thời gian bằng `<chrono>`. |
| **Mảng động (Vector):** Cơ chế mảng động co giãn kích thước gấp đôi (`capacity * 2`) trong `ArrayStack::expand()` và `Browser::expandTabs()`. |
| **Danh sách liên kết đơn:** Cấu trúc nút `Node(data, next)` và thao tác chèn/xóa tại đầu danh sách `head` trong `LinkedStack`. |
| **Ngăn xếp (Stack – LIFO):** Nguyên lý LIFO (`push`, `pop`, `top`, `isEmpty`, `size`) và mô hình hai Stack đối xứng cho Back / Forward. |

---

## 3. Tính năng đã hoàn thành

### 7 chức năng bắt buộc trên một tab (`BrowserTab`)
1. **Mở trang mới (`visit`)**: Đẩy trang hiện tại vào `backStack`, cập nhật `currentPage`, xóa sạch `forwardStack`. Mở lại cùng URL vẫn được tính là một lần truy cập mới.
2. **Quay lại 1 bước (`back`)**: Đẩy `currentPage` vào `forwardStack`, lấy đỉnh `backStack` làm trang hiện tại.
3. **Tiến tới 1 bước (`forward`)**: Đối xứng với `back()`.
4. **Quay lại / Tiến tới `k` bước (`backSteps(k)`, `forwardSteps(k)`)**: Lặp tối đa `k` bước, tự dừng khi chạm giới hạn lịch sử và thông báo chính xác số bước thực tế (`steps/k`).
5. **Tải lại trang hiện tại (`refresh`)**: Mô phỏng tải lại trang mà không làm thay đổi `backStack` hay `forwardStack`.
6. **Hiển thị trạng thái & lịch sử 2 hướng (`display`)**: In trang hiện tại, lịch sử Back và lịch sử Forward theo đúng thứ tự từ đỉnh xuống đáy mà không làm mất dữ liệu Stack.
7. **Lưu và nạp phiên làm việc (`saveSession` / `loadSession`)**: Lưu/khôi phục trạng thái `hasCurrent`, `currentPage` và đúng thứ tự đáy → đỉnh của cả hai Stack qua tệp văn bản `.txt`.

### Phần mở rộng đã chọn: Quản lý nhiều tab độc lập (`Browser`)
- Mở tab mới (`openNewTab`), chuyển tab (`switchTab`), đóng tab kèm giải phóng bộ nhớ (`closeTab`), liệt kê danh sách toàn bộ các tab (`listTabs`), và lưu/khôi phục phiên làm việc của tất cả các tab cùng lúc (`saveAllSessions` / `loadAllSessions`).

### Kiểm thử & Xử lý an toàn
- Tích hợp hàm `runTestsAndBenchmark()` (Menu `14`) kiểm thử tự động đủ **5 kịch bản bắt buộc**: phiên rỗng, trùng URL, Back rồi mở mới xóa Forward, `k` vượt lịch sử, lưu/khôi phục nhiều tab và **Benchmark `N = 100,000` phần tử**.
- Hàm `readInt()` chống nhập sai kiểu dữ liệu và chống trôi lệnh `getline()`.

---

## 4. Cấu trúc thư mục

```text
project/
├── include/
│   ├── Page.h                   # Struct Page (url, title)
│   ├── Stack.h                  # Lớp cơ sở trừu tượng Stack
│   ├── ArrayStack.h             # Khai báo ArrayStack (Mảng động)
│   ├── LinkedStack.h            # Khai báo LinkedStack (Danh sách liên kết đơn)
│   ├── BrowserTab.h             # Khai báo BrowserTab (7 chức năng bắt buộc)
│   ├── Browser.h                # Khai báo Browser (Mở rộng đa tab)
│   └── Tests.h                  # Khai báo bộ kiểm thử & Benchmark
└── src/
    ├── ArrayStack.cpp
    ├── LinkedStack.cpp
    ├── BrowserTab.cpp
    ├── Browser.cpp
    ├── Tests.cpp
    └── main.cpp
```

---

## 5. So sánh hiệu năng `ArrayStack` vs `LinkedStack` (`N = 100,000`)

Thực nghiệm `push` `100,000` phần tử `Page` rồi `pop` toàn bộ (chọn chức năng **14** trong Menu):

| Tiêu chí | `ArrayStack` (Mảng động) | `LinkedStack` (DSLK đơn) |
|---|---|---|
| `push(page)` | `O(1)` khấu hao; xấu nhất `O(n)` khi `expand()` | Luôn `O(1)` tại `head` |
| `pop()` / `top()` | `O(1)` | `O(1)` |
| Hiển thị / Lưu phiên | `O(n)` duyệt mảng trực tiếp | `O(n)` (cần mảng tạm đảo chiều khi lưu tệp) |
| Thời gian chạy (`N = 100,000`) | `25.4362 ms` (tối ưu `-O2`) / `55.8418 ms` (phiên tương tác) | `28.6517 ms` (tối ưu `-O2`) / `43.0969 ms` (phiên tương tác) |
| Bộ nhớ đỉnh (`N = 100,000`) | `~8,192 KB` (`capacity` nhân đôi lên `131,072 × 64 B`) | `~7,031 KB` (vừa đúng `100,000 Node × 72 B`) |

---

## 6. Phân công thành viên – Nhóm 5

| Thành viên | Mã sinh viên | Lớp | Phụ trách chính |
|---|---|---|---|
| HOÀNG GIA HUY | `A52542` | `TI3801` | Thiết kế `Page`, lớp trừu tượng `Stack`, cài đặt `ArrayStack` & `LinkedStack` (Rule of Three, `expand()`, `getMemoryBytes()`). |
| NGUYỄN HOÀNG HIỆP | `A53571` | `TI3801` | Cài đặt `BrowserTab` (7 chức năng bắt buộc + Save/Load Session) và phần mở rộng đa tab `Browser`. |
| ĐOÀN TÙNG ANH | `A52693` | `TI3801` | Xây dựng `main()`, hàm nhập an toàn `readInt()`, bộ kiểm thử `runTestsAndBenchmark()`, kiểm thử toàn hệ thống. |

## 7. Lời cảm ơn

Nhóm 5 xin gửi lời cảm ơn chân thành đến thầy **Nguyễn Hữu Tiến**, giảng viên hướng dẫn học phần **Cấu trúc dữ liệu và Giải thuật** – Khoa Công nghệ Thông tin, Trường Đại học Thăng Long, đã tận tình giảng dạy, truyền đạt kiến thức nền tảng và định hướng giúp nhóm hoàn thành tốt bài tập lớn này.

Cảm ơn các thành viên trong nhóm đã phối hợp chặt chẽ trong quá trình thiết kế, cài đặt và kiểm thử dự án. Nhóm rất mong nhận được thêm ý kiến đóng góp từ thầy và mọi người để dự án ngày càng hoàn thiện hơn.
