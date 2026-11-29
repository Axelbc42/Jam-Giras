#include "CallejonOeste.h"
#include "../core/AssetManager.h"
#include "../core/AudioManager.h"
#include "../core/DialogueManager.h"
#include "../core/SceneManager.h"
#include "../utilities/GameConstants.h"
#include "../entities/clickable.h"
#include "imgui.h"

namespace
{
    const Color kTintNormal = { 200, 200, 200, 255 };
}

void CallejonOeste::Init()
{
    AssetManager* assets = AssetManager::Instance();

    if (m_background == nullptr) {
        m_background = Create<GameObject>();
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_RIGHT_DIA));
        m_background->SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
    }

    m_font = assets->GetFont(Fonts::MAIN);
}

void CallejonOeste::Update(float dt)
{
    Scene::Update(dt);
}

void CallejonOeste::Draw()
{
    Scene::Draw();
}

void CallejonOeste::OnEnter()
{
    AssetManager* assets = AssetManager::Instance();

    AudioManager::Instance()->CrossfadeTo(AssetManager::Instance()->GetMusic(Musics::PLAZA_Y_CALLEJONES), 3.f);

    if (SceneManager::Instance()->onDayState()) {
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_RIGHT_DIA));
    }
    else {
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_RIGHT_NOCHE));
    }
}

void CallejonOeste::Release()
{
}

void CallejonOeste::DrawDebugUI()
{
    ImGui::Separator();
    ImGui::Text("Plaza (clicable)");
}