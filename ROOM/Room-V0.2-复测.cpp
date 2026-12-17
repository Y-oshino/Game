// 教师复测，独立于学生作业。将本文件和 week01-room.cpp 的副本放在同一个空目录。
// 只编译本文件，不要同时编译两个 cpp。适用 C++17。
// 在 Visual Studio 开发者命令提示符运行 cl /EHsc /std:c++17 /utf-8 Room-V0.2-复测.cpp
#define main original_student_main
#include "week01-room.cpp"
#undef main
#include <iostream>

int main() {
    int total = 0, passed = 0;
    auto check = [&](bool ok, const char* label) {
        ++total;
        passed += ok;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << total << ". " << label << '\n';
    };
    auto play = [](Room& r) {
        return r.join("A") && r.join("B") && r.ready("A") && r.ready("B") && r.starts() == 1;
    };
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.leave("A") && r.join("B")
              && r.ready("B") && r.count() == 1 && r.starts() == 0,
              "A leaves before game; B alone cannot start");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("A") && r.leave("B")
              && !r.ready("A") && r.join("C") && r.ready("C") && r.starts() == 1,
              "Unready B leaves before game; A stays ready");
    }
    {
        Room r;
        check(play(r) && !r.leave("X") && r.count() == 2 && r.starts() == 1
              && !r.ready("A") && !r.join("X"), "Unknown player cannot leave an active game");
    }
    {
        Room r;
        check(play(r) && r.leave("A") && !r.leave("A") && r.leave("B") && r.count() == 0
              && r.starts() == 1 && r.join("C") && r.join("D") && r.ready("C")
              && r.ready("D") && r.starts() == 2, "Empty room retains its history");
    }
    {
        Room r;
        check(play(r) && r.leave("A") && r.ready("B") && r.starts() == 1,
              "After game ends, B can ready again");
    }
    {
        Room r;
        check(play(r) && r.leave("A") && r.join("A") && r.ready("A") && r.starts() == 1
              && r.ready("B") && r.starts() == 2, "Returning A needs B's new ready");
    }
    {
        Room r;
        check(play(r) && r.leave("A") && r.join("C") && r.ready("C") && r.starts() == 1
              && r.ready("B") && r.starts() == 2, "New player C needs B's new ready");
    }
    {
        Room r, other;
        check(play(r) && play(other) && other.leave("A") && r.count() == 2 && r.starts() == 1
              && !r.ready("B") && other.count() == 1 && other.starts() == 1,
              "Leave affects only one room");
    }
    std::cout << "Extra checks: " << passed << "/" << total << '\n';
    return passed == total ? 0 : 1;
}
