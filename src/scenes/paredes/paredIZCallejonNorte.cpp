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

	if (valle == nullptr)
	{
		valle = Create<Clickable>();
		valle->SetTexture(assets->GetTexture(Textures::VALLE));
		valle->FitInside(Rectangle{ 760.0f, 380.0f, 500.0f, 350.0f });
		valle->AddClickDialogue(FileName::VALLE_1);
	}

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredIZCallejonNorte::OnEnter()
{

	if (SceneManager::Instance()->onDayState()) {
		valle->SetActive(false);
	}
	else {
		valle->SetActive(true);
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
	_pared.Draw();
	Scene::Draw();

}

void paredIZCallejonNorte::Release()
{
	//el valle ya lo registra y se encarga el create
}

void paredIZCallejonNorte::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");

	Rectangle r = valle->GetRect();
	ImGui::DragFloat("x", &r.x, 1.0f);
	ImGui::DragFloat("y", &r.y, 1.0f);
	ImGui::DragFloat("ancho", &r.width, 1.0f, 10.0f, 1280.0f);
	ImGui::DragFloat("alto", &r.height, 1.0f, 10.0f, 720.0f);
	valle->SetRect(r);
}