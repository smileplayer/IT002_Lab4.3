#ifndef CTIME_H
#define CTIME_H

#include <iostream>


class CTime
{
private:
    int gio;  // Giờ  [0, 23]
    int phut; // Phút [0, 59]
    int giay; // Giây [0, 59]

    void format(); // Chuẩn hoá wrap-around — chỉ dùng nội bộ

public:
    // === THIẾT LẬP ============================================================

    explicit CTime(int h = 0, int m = 0, int s = 0); // Khởi tạo, tự chuẩn hoá nếu vượt miền

    // === GETTER ===============================================================

    int getGio()  const; // Trả về giờ  [0, 23]
    int getPhut() const; // Trả về phút [0, 59]
    int getGiay() const; // Trả về giây [0, 59]

    // === NHẬP / XUẤT ==========================================================

    friend std::istream& operator>>(std::istream& in, CTime& time);        // Nhập HH MM SS, lặp đến khi hợp lệ
    friend std::ostream& operator<<(std::ostream& out, const CTime& time); // Xuất dạng HH:MM:SS

    // === TOÁN TỬ SỐ HỌC =======================================================

    CTime  operator+(int s)  const; // Cộng s giây, trả về đối tượng mới
    CTime  operator-(int s)  const; // Trừ  s giây, trả về đối tượng mới
    int    operator-(const CTime& b) const; // Số giây chênh lệch (this - b), có dấu

    CTime& operator++();    // Prefix  ++: cộng 1 giây, trả về *this
    CTime& operator--();    // Prefix  --: trừ  1 giây, trả về *this
    CTime  operator++(int); // Postfix ++: trả về bản sao trước khi cộng
    CTime  operator--(int); // Postfix --: trả về bản sao trước khi trừ

    friend CTime operator+(int s, const CTime& t); // Hỗ trợ s + t (giây + CTime)

    // === TOÁN TỬ SO SÁNH ======================================================

    bool operator==(const CTime& b) const; // Bằng nhau (cùng giờ, phút, giây)
    bool operator< (const CTime& b) const; // Nhỏ hơn (sớm hơn trong ngày)
    bool operator> (const CTime& b) const; // Lớn hơn (muộn hơn trong ngày)
    bool operator<=(const CTime& b) const; // Nhỏ hơn hoặc bằng
    bool operator>=(const CTime& b) const; // Lớn hơn hoặc bằng
    bool operator!=(const CTime& b) const; // Khác nhau
};

#endif // CTIME_H
