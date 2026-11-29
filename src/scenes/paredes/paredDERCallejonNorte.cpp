#include "paredDERCallejonNorte.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "imgui.h"

void paredDERCallejonNorte::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (silueta == nullptr) {
		silueta = Create<Clickable>();
		silueta->SetTexture(assets->GetTexture(Textures::BUFON));
		silueta->FitInside(Rectangle{ 760.0f, 380.0f, 500.0f, 350.0f });
		silueta->AddClickDialogue(FileName::BUFON_1);
	}

	_valleInclan.SetTexture(assets->GetTexture(Textures::BUFON));
	_valleInclan.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

	m_font = assets->GetFont(Fonts::MAIN);

	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredDERCallejonNorte::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	if (SceneManager::Instance()->onDayState()) {
		silueta->SetActive(false);
	}
	else {
		silueta->SetActive(true);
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
	Scene::Draw();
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