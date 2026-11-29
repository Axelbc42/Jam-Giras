#include "paredDERCallejonOeste.h"
#include "../../core/AssetManager.h"
#include "../../utilities/GameConstants.h"
#include "../../entities/items/door.h"
#include "../../entities/items/key.h"
#include "../../core/DoorManager.h"
#include "../../core/DialogueManager.h"
#include "../../core/SceneManager.h"
#include "../../core/DiaryManager.h"
#include "imgui.h"

void paredDERCallejonOeste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	if (silueta == nullptr)
	{
		silueta = Create<Clickable>();
		silueta->SetTexture(assets->GetTexture(Textures::BUFON_SILUETA));
		silueta->FitInside(Rectangle{ 500.0f, 200.0f, 600.0f, 500.0f });
		silueta->AddClickDialogue(FileName::BUFON_1);
		silueta->AddCallback([]() {
			DiaryManager::Instance()->SetActiveNode(ESPERPENTO, true);
		});

		Door* d = dm->GetDoor(1);
		d->SetTexture(assets->GetTexture(Textures::CLOSED_DOOR));
		d->SetOpenTex(assets->GetTexture(Textures::OPENED_DOOR));
		d->SetCurrentScene(m_name);
		d->SetScene("HabitacionNoroeste");
		d->SetRect(Rectangle{ 200.0f, 170.0f, 250.0f, 450.0f });
		Adopt(d);
	}

	_bufon.SetTexture(assets->GetTexture(Textures::BUFON));
	_bufon.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
}

void paredDERCallejonOeste::OnEnter()
{
	if (SceneManager::Instance()->onDayState()) {
		silueta->SetActive(true);
	}
	else {
		silueta->SetActive(true);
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

	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::BUFON_1 || act == FileName::BUFON_2 ||
		act == FileName::BUFON_3 || act == FileName::BUFON_4 ||
		act == FileName::BUFON_5 ) {
		_bufon.Draw();
	}

	if (!SceneManager::Instance()->onDayState()) {
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight, { 0, 0, 0, 100 });
	}
}

void paredDERCallejonOeste::Release()
{
	//el bufon ya lo registra y se encarga el create
}

void paredDERCallejonOeste::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");

	Rectangle r = silueta->GetRect();
	ImGui::DragFloat("x", &r.x, 1.0f);
	ImGui::DragFloat("y", &r.y, 1.0f);
	ImGui::DragFloat("ancho", &r.width, 1.0f, 10.0f, 1280.0f);
	ImGui::DragFloat("alto", &r.height, 1.0f, 10.0f, 720.0f);
	silueta->SetRect(r);
}