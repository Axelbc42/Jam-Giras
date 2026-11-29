#include "FinalScene.h"
#include "../core/AssetManager.h"
#include "../utilities/GameConstants.h"
#include "../entities/items/door.h"
#include "../entities/items/key.h"
#include "../core/DoorManager.h"
#include "../core/Inventory.h"
#include "../core/DialogueManager.h"
#include "../core/SceneManager.h"
#include "../core/DiaryManager.h"
#include "imgui.h"

void FinalScene::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);

	_bufon.SetTexture(assets->GetTexture(Textures::BUFON));
	_bufon.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

}

void FinalScene::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

}

void FinalScene::Update(float dt)
{
	Scene::Update(dt);

	if (!SceneManager::Instance()->IsFading() && !textOpened) {
		textOpened = true;
		finished = true;
		DialogueManager::Instance()->OpenText(FileName::BUFON_FINAL_1);
	}

	if (!DialogueManager::Instance()->isActive() && finished) {
		SceneManager::Instance()->ChangeScene("Menu");
	}
}

void FinalScene::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void FinalScene::Draw()
{
	_pared.Draw();
	Scene::Draw();

	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::BUFON_FINAL_1 || act == FileName::BUFON_FINAL_2 ||
		act == FileName::BUFON_FINAL_3 || act == FileName::BUFON_FINAL_4) {
		_bufon.Draw();
	}

}

void FinalScene::Release()
{
	//el window ya lo registra y se encarga el create
}

void FinalScene::DrawDebugUI()
{

}