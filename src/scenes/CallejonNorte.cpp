#include "CallejonNorte.h"
#include "../core/AssetManager.h"
#include "../core/AudioManager.h"
#include "../core/DialogueManager.h"
#include "../core/SceneManager.h"
#include "../utilities/GameConstants.h"
#include "../entities/clickable.h"
#include "imgui.h"


void CallejonNorte::Init()
{
    Scene::Init();
    AssetManager* assets = AssetManager::Instance();

    if (m_background == nullptr) {
        m_background = Create<GameObject>();
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_RIGHT_DIA));
        m_background->SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
    }

}

void CallejonNorte::Update(float dt)
{

}

void CallejonNorte::Draw()
{
    Scene::Draw();
}

void CallejonNorte::OnEnter()
{
    AssetManager* assets = AssetManager::Instance();

    AudioManager::Instance()->CrossfadeTo(AssetManager::Instance()->GetMusic(Musics::PLAZA_Y_CALLEJONES), 3.f);

    if (SceneManager::Instance()->onDayState()) {
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_FRONT_DIA));
    }
    else {
        m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_FRONT_NOCHE));
    }
}

void CallejonNorte::Release()
{

}

void CallejonNorte::DrawDebugUI()
{

}