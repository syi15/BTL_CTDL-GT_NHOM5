#ifndef PAGE_H
#define PAGE_H

#include <string>

// 1. ĐỐI TƯỢNG DỮ LIỆU TRANG WEB (PAGE) - TV1 phụ trách
struct Page {
    std::string url;     // Địa chỉ trang web
    std::string title;   // Tiêu đề trang web

    Page(const std::string& u = "", const std::string& t = "") : url(u), title(t) {}
};

#endif // PAGE_H
