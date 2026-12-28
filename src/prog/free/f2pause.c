#include "common.h"
#include "fmmap.h"
#include "f2info.h"
#include "desktop_pointer.h"

void func_free_01F786F8(void)
{
    int choice;
    func_00161070();
    func_00161178(2, "ステータス");
    if (func_0015C928() != 6)
        func_00161178(3, "機密情報");
    func_00161178(0, "オプション");
    func_00161178(1, "キャンセル");
    DESKTOP_BACK(1);
    choice = func_00161348();
    func_001614C8();
    if (choice != 1) {
        func_00169C48(63, 48);
        func_free_01F58178(0);
        func_free_01F74720();
        func_00169BC8(63);
        switch (choice) {
        case 2:
            func_free_01F76F28();
            break;
        case 3:
            func_free_01F779C0();
            break;
        case 0:
            func_0017C2B8();
            break;
        }
        func_free_01F746C8();
        func_free_01F58178(1);
    }
}

void func_free_01F78828(void)
{
    func_free_01F4AF28();
    func_free_01F747F0();
    func_free_01F786F8();
    func_free_01F747C0();
    func_free_01F4AF58();
}
