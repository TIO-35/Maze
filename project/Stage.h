#pragma once
#include "./Library/GameObject.h"
#include "Source/Screen.h"
#include "Source/global.h"


class Stage :
	public GameObject
{
public:
	Stage();
	~Stage();
	void Update() override;
	void Draw() override;

};