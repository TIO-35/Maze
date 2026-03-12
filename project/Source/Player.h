#pragma once
#include "../Library/GameObject.h"
#include "../Source/global.h"

class Player :
	public GameObject
{
public:
	Player();
	~Player();
	void Update() override;
	void Draw() override;
	Point GetPlayerPos() { return pos_; }
private:
	int hImage_;
	Point pos_;
	DIR dir_;
};