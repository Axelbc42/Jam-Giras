#pragma once

#include "raylib.h"
#include "../Scene.h"
#include "../../entities/Clickable.h"

class paredIZCallejonNorte : public Scene
{
public:
    paredIZCallejonNorte(const std::string& name) : Scene(name) {}

    void Init() override;
    void Draw() override;
    void Release() override;
    void DrawDebugUI() override;
    void OnEnter() override;
    void Update(float dt) override;
    void OnExit() override; //Provisional de momento para cerrar los textos

private:
    Clickable* valle = nullptr;
    Font m_font{};
    GameObject _pared;

};