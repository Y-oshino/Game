// 将本文件与 week01-room.cpp 的副本放在同一个目录，仅编译本文件。
// 使用 C++17。第 6 和 7 项分别建立新房间，避免前一个操作影响后一个结果。
#define main student_main
#include "week01-room.cpp"
#undef main

int main() {
    int total = 0, passed = 0;
    auto check = [&](bool ok, const char* label) {
        ++total;
        passed += ok;
        std::cout << (ok ? "PASS " : "FAIL ") << total << ". " << label << '\n';
    };
    auto fresh = [](Room& r) {
        return r.join("A") && r.disconnect("A") && r.leave("A")
            && r.count() == 0 && r.join("A") && r.count() == 1;
    };
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("A") && r.disconnect("A")
            && !r.join("C") && !r.ready("A") && r.count() == 2 && r.ready("B")
            && r.starts() == 0 && r.reconnect("A") && r.starts() == 0
            && r.ready("A") && r.starts() == 1, "Ready A disconnects");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("B") && r.disconnect("A")
            && r.reconnect("A") && r.ready("A") && r.starts() == 1, "B stays ready");
    }
    {
        Room r;
        check(!r.disconnect("X") && !r.reconnect("X") && r.count() == 0
            && r.join("A") && !r.reconnect("A") && r.disconnect("A") && !r.disconnect("A")
            && !r.join("A") && r.reconnect("A") && !r.reconnect("A"), "Reject invalid requests");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("A") && r.ready("B")
            && !r.disconnect("A") && !r.reconnect("B") && r.leave("A") && r.join("C")
            && r.ready("B") && r.ready("C") && r.starts() == 2, "Active game");
    }
    {
        Room r;
        check(r.join("A") && r.disconnect("A") && r.leave("A") && !r.reconnect("A")
            && r.count() == 0 && r.join("B") && r.join("C"), "Leave releases capacity");
    }
    {
        Room r;
        check(fresh(r) && !r.reconnect("A"), "Fresh A is already online");
    }
    {
        Room r;
        check(fresh(r) && r.disconnect("A"), "Fresh A can disconnect");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.disconnect("A") && r.disconnect("B")
            && r.count() == 2 && r.reconnect("B") && r.ready("B") && r.reconnect("A")
            && r.ready("A") && r.starts() == 1, "Both players went offline");
    }
    std::cout << "Extra checks: " << passed << "/" << total << '\n';
    return passed == total ? 0 : 1;
}
