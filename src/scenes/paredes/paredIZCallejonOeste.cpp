#include "paredIZCallejonOeste.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "imgui.h"

void paredIZCallejonOeste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (window == nullptr)
	{
		window = Create<Interactuable>();
		window->SetTexture(assets->GetTexture(Textures::WINDOW));
		window->FitInside(Rectangle{ 400, 100.0f, 500.0f, 350.0f });
		window->AddHoverDialogue(FileName::VENTANA_3_1);
	}

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
}

void paredIZCallejonOeste::OnEnter()
{

	if (SceneManager::Instance()->onDayState()) {
		window->SetActive(true);
	}
	else {
		window->SetActive(true);
	}
}

void paredIZCallejonOeste::Update(float dt)
{
	Scene::Update(dt);
}

void paredIZCallejonOeste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredIZCallejonOeste::Draw()
{
	_pared.Draw();
	Scene::Draw();
	if (!SceneManager::Instance()->onDayState()) {
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight, { 0, 0, 0, 100 });
	}
}

void paredIZCallejonOeste::Release()
{
	//el window ya lo registra y se encarga el create
}

void paredIZCallejonOeste::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");

	Rectangle r = window->GetRect();
	ImGui::DragFloat("x", &r.x, 1.0f);
	ImGui::DragFloat("y", &r.y, 1.0f);
	ImGui::DragFloat("ancho", &r.width, 1.0f, 10.0f, 1280.0f);
	ImGui::DragFloat("alto", &r.height, 1.0f, 10.0f, 720.0f);
	window->SetRect(r);
}