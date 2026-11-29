#include "paredDERCallejonEste.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/Inventory.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "../../core/DiaryManager.h"
#include "imgui.h"

void paredDERCallejonEste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (window == nullptr) {
		window = Create<Interactuable>();
		window->SetTexture(assets->GetTexture(Textures::WINDOW));
		window->FitInside(Rectangle{ 100, 100.0f, 500.0f, 350.0f });
		window->AddHoverDialogue(FileName::VENTANA_2_1);
	}

	if (silueta == nullptr) {
		silueta = Create<Clickable>();
		silueta->SetTexture(assets->GetTexture(Textures::MIRGUIA_SILUETA));
		silueta->FitInside(Rectangle{ 500.0f, 200.0f, 600.0f, 500.0f });
		silueta->AddClickDialogue(FileName::MANUEL_MURGUIA_1);
		silueta->AddCallback([]() {
			DiaryManager::Instance()->SetActiveNode(CANOURO, true);
		});
	}

	_manuelMurguia.SetTexture(assets->GetTexture(Textures::MURGUIA));
	_manuelMurguia.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredDERCallejonEste::OnEnter()
{

}

void paredDERCallejonEste::Update(float dt)
{
	Scene::Update(dt);
	if (window->IsHovered()) {
		DiaryManager::Instance()->SetActiveNode(CONTEXTO, true);
	}

	if (SceneManager::Instance()->onDayState()) {
		_pared.SetTint(WHITE);
	}
	else {
		_pared.SetTint(DARKGRAY);
	}
}

void paredDERCallejonEste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredDERCallejonEste::Draw()
{
	_pared.Draw();
	Scene::Draw();

	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::MANUEL_MURGUIA_1 || act == FileName::MANUEL_MURGUIA_2 ||
		act == FileName::MANUEL_MURGUIA_3) {
		_manuelMurguia.Draw();
	}

	if (SceneManager::Instance()->onDayState()) {
		
	}
}

void paredDERCallejonEste::Release()
{
	//el window ya lo registra y se encarga el create
}

void paredDERCallejonEste::DrawDebugUI()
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