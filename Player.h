#pragma once
#include <vector>
#include "Command.h"

class Player
{
public:
	std::vector<Command> commandHistory;
	Player();
	~Player();
};

