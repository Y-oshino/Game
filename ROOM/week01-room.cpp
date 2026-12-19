// 第一周练习 | 双人房间 | C++17
// 在 Visual Studio 中新建空的控制台项目，把本文件作为唯一的 .cpp 文件运行。
// 也可在 Visual Studio 开发者命令提示符中使用以下命令
// cl /EHsc /std:c++17 /utf-8 week01-room.cpp
// 初次运行应为 0/5。先让第 1 项通过，今天就可以停。
// 只改 Room 类。用什么容器由你决定，下面提供几个常用的头文件。
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class User {
public:
    User() :
        name(""), isonline(false), isready(false) {
    }
    User(const std::string& name, bool isonline = false, bool isready = false) :
        name(name), isonline(isonline), isready(isready) {
    }
    bool getisonline() const { return isonline; }
    void setisonline(bool is) { isonline = is; }

    bool getisready() const { return isready; }
    void setisready(bool is) { isready = is; }
private:
    std::string name;
    bool isonline;
    bool isready;
};

enum class PlayerState {
    Offline,
    Online,
    Ready
};
class Room {
public:
    // 玩家名非空。首次加入成功返回 true，重复、已满或已开局时返回 false。
    bool join(const std::string& name) {
        auto it = player.find(name);
        if (it == player.end() && count() < 2) {
            player.emplace(name,User(name,true));
            return true;
        }
        return false;
    }
    bool disconnect(const std::string& name) {
        auto it = player.find(name);
        if (it == player.end() || !it->second.getisonline() || isstart) {
            return false;
        }
        it->second.setisonline(false);
        //disconnectplayer.emplace(name);
        if (it->second.getisready() && !isstart) {
            it->second.setisready(false);
            readyplayer--;
        }
        return true;
    }
    bool reconnect(const std::string& name) {
        auto it = player.find(name);
        //auto It = disconnectplayer.find(name);
        if ( it == player.end() || it->second.getisonline() || isstart) {
            return false;
        }
        //disconnectplayer.erase(name);
        it->second.setisonline(true);
        return true;
    }
    bool leave(const std::string& name) {
        auto it = player.find(name);
        if (it == player.end()) {
            return false;
        }
        if (it->second.getisready()) {
            readyplayer--;
        }
        player.erase(it);
        //disconnectplayer.erase(name);
        if (isstart) {
            for (auto& its : player) {
                its.second.setisready(false);
            }
            readyplayer = 0;
            isstart = false;
        }
        return true;
    }
    size_t count() const {
        return player.size();
    }
    bool ready(const std::string& name) {
        auto it = player.find(name);
        if (it == player.end() || isstart || it->second.getisready() || !it->second.getisonline()) {
            return false;
        }
        it->second.setisready(true);
        readyplayer++;
        if (readyplayer == 2) {
            isstart = true;
            startnum++;
        }
        return true;
    }
    int starts() const {
        return startnum;
    }
private:
    std::unordered_map<std::string, User> player;
    //std::unordered_set<std::string> disconnectplayer;
    bool isstart = false;
    int readyplayer = 0;
    int startnum = 0;
};


// 以下为验收用例。每项使用全新的房间，先不要改动。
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
    std::cout << "Score: " << passed << "/" << score << '\n';
    return passed == score ? 0 : 1;
}
