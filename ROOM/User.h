#pragma once
#include <string>
enum class PlayerState {
	Offline,//离线
	Online,//在线未准备
	Ready//在线已准备
};
class User {
public:
	User();
	User(const std::string& name);
	PlayerState getState() const;
	void setState(PlayerState newstate);
private:
	std::string name;
	PlayerState state;
};