#include "paredDERCallejonNorte.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "../../core/DiaryManager.h"
#include "imgui.h"

void paredDERCallejonNorte::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (silueta == nullptr) {
		silueta = Create<Clickable>();
		silueta->SetTexture(assets->GetTexture(Textures::VALLE_SILUETA));
		silueta->FitInside(Rectangle{ 300.0f, 200.0f, 600.0f, 500.0f });
		silueta->AddClickDialogue(FileName::VALLE_1);
		silueta->AddCallback([this]() {
			DiaryManager::Instance()->SetActiveNode(LUCES_DE_BOHEMIA, true);
			silueta->ResetCallbacks();
		});
	}

	_valleInclan.SetTexture(assets->GetTexture(Textures::VALLE));
	_valleInclan.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

	m_font = assets->GetFont(Fonts::MAIN);

	k = dm->GetKey(1);
	k->SetTexture(assets->GetTexture(Textures::ITEM_KEY_1));
	k->SetRect(Rectangle{ 500.0f, 400.0f, 80.0f, 80.0f });
	k->SetCurrentScene("DERCallejonOeste");
	k->AddCallback([this]() {
		k->ResetCallbacks();
		Inventory::Instance()->AddObject(k, FileName::KEY_INFO);
	});
	Adopt(k);

	_pared.SetTexture(assets->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
}

void paredDERCallejonNorte::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	if (SceneManager::Instance()->onDayState()) {
		silueta->SetActive(false);
		k->SetActive(false);
	}
	else {
		silueta->SetActive(true);
		k->SetActive(true);
	}
}

void paredDERCallejonNorte::Update(float dt)
{
	Scene::Update(dt);
}

void paredDERCallejonNorte::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredDERCallejonNorte::Draw()
{
	_pared.Draw();
	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::VALLE_1 || act == FileName::VALLE_2 ||
		act == FileName::VALLE_3 || act == FileName::VALLE_4 ||
		act == FileName::VALLE_5 ) {
		_valleInclan.Draw();
	}
	Scene::Draw();

	if (!SceneManager::Instance()->onDayState()) {
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight, { 0, 0, 0, 100 });
	}
}

void paredDERCallejonNorte::Release()
{
	//el mirror ya lo registra y se encarga el create
}

void paredDERCallejonNorte::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");
}