#include "paredDERCallejonOeste.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "imgui.h"

void paredDERCallejonOeste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (bufon == nullptr)
	{
		bufon = Create<Clickable>();
		bufon->SetTexture(assets->GetTexture(Textures::BUFON));
		bufon->FitInside(Rectangle{ 760.0f, 380.0f, 500.0f, 350.0f });
		bufon->AddClickDialogue(FileName::BUFON_1);
	}

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredDERCallejonOeste::OnEnter()
{

	if (SceneManager::Instance()->onDayState()) {
		bufon->SetActive(true);
	}
	else {
		bufon->SetActive(false);
	}
}

void paredDERCallejonOeste::Update(float dt)
{
	Scene::Update(dt);
}

void paredDERCallejonOeste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredDERCallejonOeste::Draw()
{
	_pared.Draw();
	Scene::Draw();

}

void paredDERCallejonOeste::Release()
{
	//el bufon ya lo registra y se encarga el create
}

void paredDERCallejonOeste::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");

	Rectangle r = bufon->GetRect();
	ImGui::DragFloat("x", &r.x, 1.0f);
	ImGui::DragFloat("y", &r.y, 1.0f);
	ImGui::DragFloat("ancho", &r.width, 1.0f, 10.0f, 1280.0f);
	ImGui::DragFloat("alto", &r.height, 1.0f, 10.0f, 720.0f);
	bufon->SetRect(r);
}