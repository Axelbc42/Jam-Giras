#pragma once
#include "Scene.h"
#include "raylib.h"
class Bar : public Scene
{
public:
	Bar(std::string name) : Scene(name) {}
	void Init() override;
	void Update(float dt) override;
	void Draw() override;
	void DrawDebugUI() override;
	void Release() override;

	void OnEnter() override;
	void OnExit() override;

private:
	Clickable* _clock;
	GameObject* _bigHand;
	GameObject* _smallHand;
	Sound _handsTickSFX{};

	Clickable* silueta = nullptr;
	GameObject _estrella;
	Texture2D _background{};
	Rectangle _backgroundHS{};
};
