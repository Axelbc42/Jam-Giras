#include "PuertaBar.h"
#include "../core/AssetManager.h"
#include "../core/SceneManager.h"

void PuertaBar::Init()
{
	AssetManager* assets = AssetManager::Instance();

	_puertaBar.SetTexture(AssetManager::Instance()->GetTexture(Textures::CLOSED_DOOR));
	_puertaBar.SetRect(Rectangle{ 150.0f, 170.0f, 250.0f, 450.0f });
	_puertaBar.AddCallback([this]() {
		SceneManager::Instance()->ChangeScene("Bar");
		});

	if (m_background == nullptr) {
		m_background = Create<GameObject>();
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_BAR_DIA));
		m_background->SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	}
}

void PuertaBar::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	if (SceneManager::Instance()->onDayState()) {
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_BAR_DIA));
	}
	else {
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_BAR_NOCHE));
	}
}

void PuertaBar::Update(float dt)
{
	Scene::Update(dt);
	_puertaBar.Update(dt);
}

void PuertaBar::Draw()
{
	Scene::Draw();
	_puertaBar.Draw();
}

void PuertaBar::Release()
{

}

void PuertaBar::DrawDebugUI()
{

}