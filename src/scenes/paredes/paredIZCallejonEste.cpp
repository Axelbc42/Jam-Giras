#include "paredIZCallejonEste.h"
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

void paredIZCallejonEste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (window == nullptr)
	{
		window = Create<Interactuable>();
		window->SetTexture(assets->GetTexture(Textures::WINDOW));
		window->FitInside(Rectangle{ 600, 100.0f, 500.0f, 350.0f });
		window->AddHoverDialogue(FileName::VENTANA_1);
	}

	Door* d = dm->GetDoor(0);
	d->SetTexture(assets->GetTexture(Textures::CLOSED_DOOR));
	d->SetOpenTex(assets->GetTexture(Textures::OPENED_DOOR));
	d->SetScene("HabitacionNoreste");
	d->SetCurrentScene(m_name);
	d->SetRect(Rectangle{ 200.0f, 170.0f, 250.0f, 450.0f });
	Adopt(d);

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredIZCallejonEste::OnEnter()
{

	if (SceneManager::Instance()->onDayState()) {
		window->SetActive(true);
	}
	else {
		window->SetActive(true);
	}
}

void paredIZCallejonEste::Update(float dt)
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

void paredIZCallejonEste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredIZCallejonEste::Draw()
{
	_pared.Draw();
	Scene::Draw();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void paredIZCallejonEste::Release()
{
	//el window ya lo registra y se encarga el create
}

void paredIZCallejonEste::DrawDebugUI()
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