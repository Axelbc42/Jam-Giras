#include "paredIZCallejonNorte.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "imgui.h"

void paredIZCallejonNorte::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	m_font = assets->GetFont(Fonts::MAIN);
	_pared = Create<GameObject>();
	_pared->SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared->SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });

	Key* k = dm->GetKey(0);
	k->SetTexture(assets->GetTexture(Textures::ITEM_KEY_1));
	k->SetRect(Rectangle{ 100.0f, 550.0f, 80.0f, 80.0f });
	k->SetCurrentScene("IZCallejonEste");
	k->AddCallback([k]() {
		k->ResetCallbacks();
		Inventory::Instance()->AddObject(k, FileName::KEY_INFO);
		});
	Adopt(k);
}

void paredIZCallejonNorte::OnEnter()
{
	if (SceneManager::Instance()->onDayState()) {
	}
	else {
	}
}

void paredIZCallejonNorte::Update(float dt)
{
	Scene::Update(dt);
}

void paredIZCallejonNorte::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredIZCallejonNorte::Draw()
{
	Scene::Draw();
	if (!SceneManager::Instance()->onDayState()) {
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight, { 0, 0, 0, 100 });
	}
}

void paredIZCallejonNorte::Release()
{
	//el valle ya lo registra y se encarga el create
}

void paredIZCallejonNorte::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");
}