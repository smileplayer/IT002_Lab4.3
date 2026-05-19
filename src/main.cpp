#include <iostream>
#include <string>
#include <cctype>
#include "CTime.h"

using namespace std;

static int readPosInt(const char* prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            if (cin.eof()) throw runtime_error ("Loi doc du lieu (EOF).");
            cin.clear();
            continue;
        }

        try
        {
            size_t pos = 0;
            int val = stoi(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && !line.empty() && val > 0) return val;
        }
        catch (...) {}

        cout << "[!] Vui long nhap so nguyen duong.\n";
    }

}

int main()
{
    CTime tA, tB;
    try
    {
        cout << "Nhap thoi diem tA:\n";
        cin >> tA;
        cout << "Nhap thoi diem tB:\n";
        cin >> tB;

        cout << "\n=== THONG TIN THOI DIEM ===\n"
             << " Thoi diem tA: " << tA << '\n'
             << " Thoi diem tB: " << tB << '\n';

        cout << "\n=== TINH TOAN ===\n";
        // Hiệu hai thời điểm
        cout << " tB - tA = " << (tB - tA) << " giay\n";
        int num = readPosInt("\n Nhap so giay can cong/tru: ");
        cout << "  tA + " << num << " = " << (tA + num) << "\n"
             << "  tA - " << num << " = " << (tA - num) << "\n"
             << "  " << num <<  " + tB = " << (num + tB) << "\n";

        // Prefix / postfix
        CTime t1 = tA;  ++t1;
        cout << "\n  Neu ++tA thi tA = " << t1 << "\n";

        CTime t2 = tA;  --t2;
        cout << "  Neu --tA thi tA = " << t2 << "\n";

        CTime t3 = tA;  CTime old3 = t3++;
        cout << "  Neu tA++ thi tra ve: " << old3
             << "  | sau do tA = " << t3 << "\n";

        CTime t4 = tA;  CTime old4 = t4--;
        cout << "  Neu tA-- thi tra ve: " << old4
             << "  | sau do tA = " << t4 << "\n";

        // So sánh
        cout << "\n=== SO SANH ===\n"
             << " So sanh " << tA << " vs " << tB << ":\n"
             << "   tA < tB: " << (tA < tB ? "true" : "false") << "\n"
             << "   tA == tB: " << (tA == tB ? "true" : "false") << "\n"
             << "   tA > tB: " << (tA > tB ? "true" : "false") << "\n";
    }
    catch (const runtime_error& e)
    {
        cout << "\n[!] " << e.what() << "\n";
        return 1;
    }
    return 0;
}
