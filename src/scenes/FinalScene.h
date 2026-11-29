#pragma once
#include "raylib.h"
#include "Scene.h"
#include "../entities/Clickable.h"

class FinalScene : public Scene
{
public:
	FinalScene(const std::string& name) : Scene(name) {}

	void Init() override;
	void Draw() override;
	void Release() override;
	void DrawDebugUI() override;
	void OnEnter() override;
	void Update(float dt) override;
	void OnExit() override;

private:
	Font m_font{};
	GameObject _pared;
	Clickable* mirror = nullptr;
	GameObject _bufon;
	std::vector<GameObject> _finalCinematics;
	bool textOpened = false;
	bool finished = false;
	float _elapsedT = 0.f;
	static constexpr float _CINEMATIC_DURATION = 5.f;
	static constexpr float kCinematicFade = 0.75f;
	size_t idx = 0;
	bool _onCinematic = true;

};