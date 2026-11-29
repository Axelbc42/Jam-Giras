#pragma once

#include "raylib.h"
#include "../Scene.h"
#include "../../entities/Clickable.h"
#include "../../entities/GameObject.h"

class paredDERCallejonNorte : public Scene
{
public:
    paredDERCallejonNorte(const std::string& name) : Scene(name) {}

    void Init() override;
    void Draw() override;
    void Release() override;
    void DrawDebugUI() override;
    void OnEnter() override;
    void Update(float dt) override;
    void OnExit() override; 

private:
    Clickable* mirror = nullptr;
    Font m_font{};

    GameObject _pared;
};