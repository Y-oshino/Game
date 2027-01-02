#include <iostream>
#include "Room.h"
// 测试用例
int main() {
    int score = 0,passed = 0;
    auto check = [&](bool ok, const char* name) {
        ++score;
        passed += ok ? 1 : 0;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "." << '\n';
    };
    {
        Room r;
        check(r.count() == 0 && r.join("A") && !r.join("A") && r.count() == 1,
              "1. One player, no duplicate");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && !r.join("C") && r.count() == 2,
              "2. Room capacity is two");
    }
    {
        Room r;
        check(r.join("A") && !r.ready("X") && r.count() == 1 && r.ready("A")
              && r.join("B") && r.starts() == 0, "3. Ignore outsiders, wait for B");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("B") && !r.ready("B")
              && r.starts() == 0 && r.ready("A") && r.starts() == 1,
              "4. Two different players must be ready");
    }
    {
        Room r, other;
        check(r.join("X") && r.join("Y") && r.ready("X") && r.ready("Y")
              && !r.ready("Y") && !r.ready("X") && !r.join("Z") && r.starts() == 1
              && other.starts() == 0 && other.count() == 0, "5. Start once, independent rooms");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.leave("A") && r.join("B")
              && r.ready("B"),"6. Player disconnected");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.join("B") && r.ready("B")
              && !r.leave("C") && r.leave("A") && r.join("A") && r.ready("A") && r.ready("B")
              && r.starts() == 2, "7. Reconnect after disconnect");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.join("B") && r.ready("B")
            && r.leave("A") && r.join("C") && r.ready("C") && r.ready("B") && r.count() == 2
            && r.starts() == 2, "8. Disconnected one connect another");
    }
    {
        Room r, other;
        check(r.join("X") && r.join("Y") && r.ready("X") && r.ready("Y")
            && other.join("A") && other.join("B") && other.ready("A") && other.ready("B")
            && other.leave("A") && other.count() == 1 && other.join("X") && other.ready("X") && other.ready("B")
            && other.starts() == 2, "9. Two independent rooms");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.join("B") && r.ready("B")
            && r.leave("A") && r.count() == 1 && r.leave("B") && r.count() == 0 && r.join("C")
            && r.join("D") && r.count() == 2 && r.starts() == 1, "10. All disconnect");
    }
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
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("A") && r.disconnect("A") && !r.join("C")
            && r.ready("B") && r.starts() == 0 && r.reconnect("A") && r.starts() == 0 && r.ready("A")
            && r.starts() == 1, "Disconnected after the A ready");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.ready("B") && r.disconnect("A")
            && r.reconnect("A") && r.ready("A") && r.starts() == 1, "Disconnected before the A ready");
    }
    {
        Room r;
        check(r.join("X") && !r.join("X") && r.disconnect("X") && !r.ready("X")
            && r.leave("X") && !r.reconnect("X") && play(r), "Others can join later after X leave");
    }
    {
        Room r;
        check(play(r) && !r.disconnect("A") && !r.reconnect("B") && r.leave("A")
            && r.join("C") && r.ready("B") && r.ready("C") && r.starts() == 2,
            "After an abnormal execution, the next round can still continue");
    }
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
    {
        Room r;
        check(r.describe("X") == "Absent" && r.starts() == 0 && r.count() == 0, "Player does not exist");
    }
    {
        Room r;
        check(r.join("A") && r.describe("A") == "Online" && r.ready("A") && r.describe("A") == "Ready",
            "Player has joined and is ready");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.disconnect("A") && r.describe("A") == "Offline",
            "The player is offline");
    }
    {
        Room r;
        const Room& view = r;
        check(
            view.describe("A") == "Absent"
            && view.count() == 0
            && view.starts() == 0,
            "Query absent player without changing room"
        );
    }
    {
        Room r;
        check(r.join("A") && !r.join("A") && r.join("B") && !r.join("B") && r.ready("A") && !r.ready("A")
            && r.describe("A") == "Ready" && r.disconnect("A") && !r.disconnect("A") && r.ready("B") && !r.ready("B"), "Check A's status");       
        const Room& view = r;
        check(view.describe("A") == "Offline" && view.describe("B") == "Ready",
            "Player A went offline before playing, while Player B is still online");
    }
    {
        Room r;
        check(r.join("A") && r.leave("A") && r.describe("A") == "Absent",
            "The player doesn't exist after leaving");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.describe("A") == "Ready" && r.disconnect("A") &&
            r.describe("A") == "Offline","A's state can change normally");
    }
    {
        Room r;
        check(r.join("A") && !r.join("A") && r.describe("A") == "Online", "Adding it again won't change A's state");
    }
    {
        Room r;
        check(r.join("A") && r.join("B") && r.describe("X") == "Absent" && r.describe("A") == "Online" && r.describe("B") == "Online",
            "Query does not change the player's status");
    }
    {
        Room r;
        const Room& view = r;
        check(r.join("A") && view.describe("A") == "Online" && view.describe("X") == "Absent" &&
            view.describe("X") == "Absent" && view.count() == 1 && view.describe("A") == "Online" &&
            view.starts() == 0 && r.join("B") && view.describe("B") == "Online" && view.count() == 2,
            "41. Repeated queries do not change room data");
    }
    {
        Room r;
        const Room& view = r;
        check(view.count() == 0 && r.join("A") && r.join("B") && view.describe("A") == "Online"
            && view.describe("B") == "Online" && r.ready("A") && view.describe("A") == "Ready" && r.disconnect("A")
            && view.describe("A") == "Offline" && view.count() == 2 && !r.join("C") && r.reconnect("A") &&
            view.describe("A") == "Online" && r.leave("A") && view.describe("A") == "Absent" && view.count() == 1
            && r.join("A") && view.describe("A") == "Online" && view.count() == 2 && view.starts() == 0,
            "42. Full boundary testing");
    }
    {
        Room r;
        User a("A");
        User b("B");

        a.setState(PlayerState::Ready);
        check(a.getState() == PlayerState::Ready && r.copyState(&a, &b) && a.getState() == PlayerState::Ready && b.getState() == PlayerState::Ready
            && !r.copyState(nullptr, &b) && !r.copyState(&a, nullptr) && !r.copyState(nullptr, nullptr) && r.copyState(&a, &a),
            "Copy player state");
    }
    std::cout << "Score: " << passed << "/" << score << '\n';
    return passed == score ? 0 : 1;
}