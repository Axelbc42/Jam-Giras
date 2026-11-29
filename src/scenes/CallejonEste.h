#pragma once
#include "Scene.h"
#include "raylib.h"
class CallejonEste : public Scene
{
public:
    CallejonEste(std::string name) : Scene(name) {}
    void Init() override;
    void Update(float dt) override;
    void Draw() override;
    void DrawDebugUI() override;
    void Release() override;
    void OnEnter() override;

private:
    //pa depurar
    GameObject* m_background;
    Font m_font{};
};

