#pragma once

#include "raylib.h"
#include "../Scene.h"
#include "../../entities/Clickable.h"

class paredDERCallejonEste : public Scene
{
public:
    paredDERCallejonEste(const std::string& name) : Scene(name) {}

    void Init() override;
    void Draw() override;
    void Release() override;
    void DrawDebugUI() override;
    void OnEnter() override;
    void Update(float dt) override;
    void OnExit() override;

private:
    Clickable* silueta = nullptr;
    Interactuable* window = nullptr;
    Font m_font{};
    GameObject _pared;
    GameObject _manuelMurguia;
};