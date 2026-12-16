// 第一周练习 | 双人房间 | C++17
// 在 Visual Studio 中新建空的控制台项目，把本文件作为唯一的 .cpp 文件运行。
// 也可在 Visual Studio 开发者命令提示符中使用以下命令
// cl /EHsc /std:c++17 /utf-8 week01-room.cpp
// 初次运行应为 0/5。先让第 1 项通过，今天就可以停。
// 只改 Room 类。用什么容器由你决定，下面提供几个常用的头文件。
#include <iostream>
#include <string>
#include <unordered_map>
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

class Room {
public:
    // 玩家名非空。首次加入成功返回 true，重复、已满或已开局时返回 false。
    bool join(const std::string& name) {
        // TODO 1. 保存成员并判断是否能加入。
        auto it = player.find(name);
        if (it == player.end() && count() < 2) {
            player.emplace(name,User(name,true));
            return true;
        }
        //if (it->second.getisonline()) {
        //    it->second.setisonline(true);
        //}
        return false;
    }
    bool leave(const std::string& name) {
        auto it = player.find(name);
        if (it == player.end()) {
            return false;
        }
        if (it->second.getisready()) {
            readyplayer--;
            isstart = false;
        }
        //it->second.setisonline(false);
        player.erase(name);
        return true;
    }
    int count() const {
        // TODO 2. 返回当前房间人数。
        return player.size();
    }
    // 只有房间成员第一次准备成功时返回 true。两人都准备好时自动开局。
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
        // TODO 3. 未加入、重复准备或已开局时返回 false。
    }
    int starts() const {
        // TODO 4. 返回这个房间累计触发开局的次数。本周每个房间只玩一局。
        return startnum;
    }
private:
    // TODO 0. 先想想要记住哪些信息。每个房间应当有独立的状态。
    std::unordered_map<std::string, User> player;
    bool isstart = false;
    int readyplayer = 0;
    int startnum = 0;
};


// 以下为验收用例。每项使用全新的房间，先不要改动。
int main() {
    int score = 0;
    auto check = [&](bool ok, const char* name) {
        score += ok ? 1 : 0;
        std::cout << (ok ? "[PASS] " : "[    ] ") << name << std::endl;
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
              && !r.leave("C") && r.leave("A") && r.join("A") && r.ready("A")
              && r.starts() == 2, "7. Reconnect after disconnect");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.join("B") && r.ready("B")
            && r.leave("A") && r.join("C") && r.ready("C") && r.count() == 2
            && r.starts() == 2, "8. Disconnected one connect another");
    }
    {
        Room r, other;
        check(r.join("X") && r.join("Y") && r.ready("X") && r.ready("Y")
            && other.join("A") && other.join("B") && other.ready("A") && other.ready("B")
            && other.leave("A") && other.count() == 1 && other.join("X") && other.ready("X")
            && other.starts() == 2, "9. Two independent rooms");
    }
    {
        Room r;
        check(r.join("A") && r.ready("A") && r.join("B") && r.ready("B")
            && r.leave("A") && r.count() == 1 && r.leave("B") && r.count() == 0 && r.join("C")
            && r.join("D") && r.count() == 2 && r.starts() == 1, "10. All disconnect");
    }
    std::cout << "Score: " << score << "/10" << std::endl;
    return score == 10 ? 0 : 1;
}
