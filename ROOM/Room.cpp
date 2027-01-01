#include "Room.h"
bool Room::join(const std::string& name) {
    auto it = player.find(name);
    if (it == player.end() && count() < 2) {
        player.emplace(name, User(name));
        return true;
    }
    return false;
}
bool Room::disconnect(const std::string& name) {
    auto it = player.find(name);
    if (it == player.end() || it->second.getState() == PlayerState::Offline || isstart) {
        return false;
    }
    if (it->second.getState() == PlayerState::Ready) {
        readyplayer--;
    }
    it->second.setState(PlayerState::Offline);
    return true;
}
bool Room::reconnect(const std::string& name) {
    auto it = player.find(name);
    if (it == player.end() || it->second.getState() != PlayerState::Offline || isstart) {
        return false;
    }
    it->second.setState(PlayerState::Online);
    return true;
}
bool Room::leave(const std::string& name) {
    auto it = player.find(name);
    if (it == player.end()) {
        return false;
    }
    if (it->second.getState() == PlayerState::Ready) {
        readyplayer--;
    }
    player.erase(it);
    if (isstart) {
        for (auto& its : player) {
            its.second.setState(PlayerState::Online);
        }
        readyplayer = 0;
        isstart = false;
    }
    return true;
}
size_t Room::count() const {
    return player.size();
}
bool Room::ready(const std::string& name) {
    auto it = player.find(name);
    if (it == player.end() || isstart || it->second.getState() != PlayerState::Online) {
        return false;
    }
    it->second.setState(PlayerState::Ready);
    readyplayer++;
    if (readyplayer == 2) {
        isstart = true;
        startnum++;
    }
    return true;
}
int Room::starts() const {
    return startnum;
}
std::string Room::describe(const std::string& name) const {
    auto it = player.find(name);
    if (it == player.end()) {
        return "Absent";
    }
    switch (it->second.getState()) {
    case PlayerState::Offline:
        return "Offline";
    case PlayerState::Online:
        return "Online";
    case PlayerState::Ready:
        return "Ready";
    }
    return "Unknown";
}
bool Room::copyState(const User* src, User* dst) {
    if (src == nullptr || dst == nullptr) {
        return false;
    }
    dst->setState(src->getState());
    return true;
}