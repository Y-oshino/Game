#include "User.h"
User::User() :
	name(""), state(PlayerState::Offline) {
}
User::User(const std::string& name) :
	name(name), state(PlayerState::Online) {
}
PlayerState User::getState() const {
	return state;
}
void User::setState(PlayerState newstate) {
	state = newstate;
}