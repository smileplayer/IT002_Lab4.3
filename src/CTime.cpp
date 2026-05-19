#include "CTime.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype> // isspace

using namespace std;

// ===============================================================================
// HẰNG SỐ NỘI BỘ
// ===============================================================================

static constexpr int SMLIM = 60; // Giới hạn phút / giây
static constexpr int HLIM  = 24; // Giới hạn giờ

// ===============================================================================
// HÀM HỖ TRỢ NỘI BỘ (static — không xuất ra ngoài file)
// ===============================================================================

/* Hàm: readNonNegInt
 * Giải thuật: 1. In prompt ra màn hình.
 *             2. Đọc toàn bộ dòng bằng getline (tránh kẹt buffer).
 *             3. Parse bằng stoi; bỏ qua khoảng trắng cuối (isspace).
 *             4. Kiểm tra giá trị >= 0; nếu không hợp lệ: thông báo, lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const string&)
 * Output    : int >= 0 hợp lệ
 */
static int readNonNegInt(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            throw runtime_error("Loi doc du lieu (EOF).");

        try
        {
            size_t pos = 0;
            int val = stoi(line, &pos);
            // Bỏ qua mọi ký tự trắng cuối dòng (\t, \r, space)
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && val >= 0)
                return val;
        }
        catch (...) {}

        cout << "  [!] Vui long nhap so nguyen khong am.\n";
    }
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo: CTime
 * Giải thuật: Gán qua initializer list, gọi format() để wrap-around
 *             về miền hợp lệ. Constructor một tham số bị đánh dấu explicit
 *             để tránh chuyển đổi ngầm từ int.
 * Input     : h — giờ (int), m — phút (int), s — giây (int)
 * Output    : Không có
 */
CTime::CTime(int h, int m, int s)
    : gio(h), phut(m), giay(s)
{
    format();
}

// ===============================================================================
// GETTER
// ===============================================================================

/* Phương thức: getGio
 * Giải thuật: Trả về thành viên gio.
 * Input     : Không có
 * Output    : int — giờ trong [0, 23]
 */
int CTime::getGio() const { return gio;  }

/* Phương thức: getPhut
 * Giải thuật: Trả về thành viên phut.
 * Input     : Không có
 * Output    : int — phút trong [0, 59]
 */
int CTime::getPhut() const { return phut; }

/* Phương thức: getGiay
 * Giải thuật: Trả về thành viên giay.
 * Input     : Không có
 * Output    : int — giây trong [0, 59]
 */
int CTime::getGiay() const { return giay; }

// ===============================================================================
// HELPER RIÊNG CỦA LỚP
// ===============================================================================

/* Phương thức: format
 * Giải thuật: 1. Floor-division giay/SMLIM → carry dồn vào phut.
 *                (C++ truncates toward zero nên điều chỉnh khi dư âm)
 *             2. Giữ giay trong [0, SMLIM-1].
 *             3. Tương tự dồn phut → gio.
 *             4. Wrap gio về [0, HLIM-1] bằng modulo + bù nếu âm.
 * Input     : Không có (thao tác trực tiếp trên gio, phut, giay)
 * Output    : Không có
 */
void CTime::format()
{
    // ── Giây → phút ──────────────────────────────────────────────────────────
    int carry = giay / SMLIM;
    if (giay % SMLIM < 0) --carry; // floor-division cho số âm
    phut += carry;
    giay -= carry * SMLIM;

    // ── Phút → giờ ───────────────────────────────────────────────────────────
    carry = phut / SMLIM;
    if (phut % SMLIM < 0) --carry;
    gio += carry;
    phut -= carry * SMLIM;

    // ── Giờ wrap-around 24h ───────────────────────────────────────────────────
    gio %= HLIM;
    if (gio < 0) gio += HLIM;
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Hàm bạn: operator>>
 * Giải thuật: 1. Đọc gio, phut, giay qua readNonNegInt (dùng cin).
 *             2. Kiểm tra từng giá trị trong miền [0,23]/[0,59]/[0,59].
 *             3. Nếu không hợp lệ: thông báo và nhập lại từ đầu.
 *             Ghi chú: readNonNegInt dùng cin trực tiếp; tham số in
 *             được giữ để đúng signature chuẩn C++ của operator>>.
 * Input     : in   — luồng nhập (istream&)
 *             time — thời điểm cần gán (CTime&)
 * Output    : istream& để hỗ trợ chuỗi nhập
 */
istream& operator>>(istream& in, CTime& time)
{

    while (true)
    {
        int h = readNonNegInt("  Nhap gio  (0-23): ");
        int m = readNonNegInt("  Nhap phut (0-59): ");
        int s = readNonNegInt("  Nhap giay (0-59): ");

        if (h >= HLIM || m >= SMLIM || s >= SMLIM)
        {
            cout << "  [!] Thoi diem khong hop le.\n\n";
            continue;
        }
        time = CTime(h, m, s);
        break;
    }
    return in;
}

/* Hàm bạn: operator<<
 * Giải thuật: In từng thành phần theo định dạng HH:MM:SS,
 *             thêm '0' đệm nếu giá trị < 10.
 * Input     : out  — luồng xuất (ostream&)
 *             time — thời điểm cần in (const CTime&)
 * Output    : ostream& để hỗ trợ chuỗi xuất
 */
ostream& operator<<(ostream& out, const CTime& time)
{
    auto pad = [&](int v)
    {
        if (v < 10) out << '0';
        out << v;
    };
    pad(time.gio);  out << ':';
    pad(time.phut); out << ':';
    pad(time.giay);
    return out;
}

// ===============================================================================
// TOÁN TỬ SỐ HỌC
// ===============================================================================

/* Phương thức: operator+ (CTime + s giây)
 * Giải thuật: Tạo CTime mới với giay + s; constructor tự format().
 * Input     : s — số giây cộng thêm (int, có thể âm)
 * Output    : CTime mới đã chuẩn hoá
 */
CTime CTime::operator+(int s) const
{
    return CTime(gio, phut, giay + s);
}

/* Phương thức: operator- (CTime - s giây)
 * Giải thuật: Tạo CTime mới với giay - s; constructor tự format().
 * Input     : s — số giây trừ đi (int, có thể âm)
 * Output    : CTime mới đã chuẩn hoá
 */
CTime CTime::operator-(int s) const
{
    return CTime(gio, phut, giay - s);
}

/* Phương thức: operator- (CTime - CTime)
 * Giải thuật: 1. Quy đổi cả hai thời điểm về tổng giây trong ngày.
 *             2. Trả về hiệu (có thể âm nếu this sớm hơn b).
 * Input     : b — thời điểm trừ (const CTime&)
 * Output    : int — số giây chênh lệch (this - b), âm nếu this < b
 */
int CTime::operator-(const CTime& b) const
{
    int thisTotal = gio * 3600 + phut * 60 + giay;
    int bTotal = b.gio * 3600 + b.phut * 60 + b.giay;
    return thisTotal - bTotal;
}

/* Hàm bạn: operator+ (s + CTime)
 * Giải thuật: Uỷ quyền cho t.operator+(s).
 * Input     : s — số giây (int); t — thời điểm (const CTime&)
 * Output    : CTime mới đã chuẩn hoá
 */
CTime operator+(int s, const CTime& t) { return t + s; }

/* Phương thức: operator++ (prefix)
 * Giải thuật: Tăng giay lên 1, gọi format(), trả về *this.
 * Input     : Không có
 * Output    : CTime& — tham chiếu đến đối tượng sau khi tăng
 */
CTime& CTime::operator++()
{
    ++giay;
    format();
    return *this;
}

/* Phương thức: operator-- (prefix)
 * Giải thuật: Giảm giay xuống 1, gọi format(), trả về *this.
 * Input     : Không có
 * Output    : CTime& — tham chiếu đến đối tượng sau khi giảm
 */
CTime& CTime::operator--()
{
    --giay;
    format();
    return *this;
}

/* Phương thức: operator++ (postfix)
 * Giải thuật: Lưu bản sao, gọi prefix ++, trả về bản sao cũ.
 * Input     : int — tham số giả phân biệt postfix
 * Output    : CTime — bản sao trước khi tăng
 */
CTime CTime::operator++(int)
{
    CTime tmp = *this;
    ++(*this);
    return tmp;
}

/* Phương thức: operator-- (postfix)
 * Giải thuật: Lưu bản sao, gọi prefix --, trả về bản sao cũ.
 * Input     : int — tham số giả phân biệt postfix
 * Output    : CTime — bản sao trước khi giảm
 */
CTime CTime::operator--(int)
{
    CTime tmp = *this;
    --(*this);
    return tmp;
}

// ===============================================================================
// TOÁN TỬ SO SÁNH
// ===============================================================================

/* Phương thức: operator==
 * Giải thuật: So sánh từng thành phần gio, phut, giay.
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu hai thời điểm giống nhau hoàn toàn
 */
bool CTime::operator==(const CTime& b) const
{
    return gio == b.gio && phut == b.phut && giay == b.giay;
}

/* Phương thức: operator<
 * Giải thuật: Quy về tổng giây trong ngày rồi so sánh.
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu this sớm hơn b trong ngày
 */
bool CTime::operator<(const CTime& b) const
{
    return (gio * 3600 + phut * 60 + giay)
         < (b.gio * 3600 + b.phut * 60 + b.giay);
}

/* Phương thức: operator>
 * Giải thuật: Uỷ quyền cho b.operator<(*this).
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu this muộn hơn b trong ngày
 */
bool CTime::operator>(const CTime& b)  const { return b < *this; }

/* Phương thức: operator<=
 * Giải thuật: Phủ định của operator>.
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu this <= b
 */
bool CTime::operator<=(const CTime& b) const { return !(b < *this); }

/* Phương thức: operator>=
 * Giải thuật: Phủ định của operator<.
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu this >= b
 */
bool CTime::operator>=(const CTime& b) const { return !(*this < b); }

/* Phương thức: operator!=
 * Giải thuật: Phủ định của operator==.
 * Input     : b — thời điểm so sánh (const CTime&)
 * Output    : true nếu hai thời điểm khác nhau
 */
bool CTime::operator!=(const CTime& b) const { return !(*this == b); }
