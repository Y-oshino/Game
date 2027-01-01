#pragma once
#include <string>
#include <unordered_map>
#include <cstddef>
#include "User.h"
class Room {
public:
	bool join(const std::string& name);
	bool disconnect(const std::string& name);
	bool reconnect(const std::string& name);
	bool leave(const std::string& name);
	std::size_t count() const;
	bool ready(const std::string& name);
	int starts() const;
	std::string describe(const std::string& name) const;
	bool copyState(const User* src,User* dst);
private:
	std::unordered_map<std::string, User> player;
	bool isstart = false;
	int readyplayer = 0;
	int startnum = 0;
};