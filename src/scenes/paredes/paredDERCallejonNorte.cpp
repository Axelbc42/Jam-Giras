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

	if (mirror == nullptr)
	{
		mirror = Create<Clickable>();
		mirror->SetTexture(assets->GetTexture(Textures::COMPLETE_MIRROR));
		mirror->FitInside(Rectangle{ 400, 200.0f, 500.0f, 350.0f });
	}

	m_font = assets->GetFont(Fonts::MAIN);

	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);
}

void paredDERCallejonNorte::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	//Esto ahora mismo esta al revés para que se viera. En realidad que este entero por el día y roto de noche
	if (SceneManager::Instance()->onDayState()) {
		mirror->SetTexture(assets->GetTexture(Textures::BROKEN_MIRROR));
		mirror->AddCallback([this]() {SceneManager::Instance()->ChangeScene("MirrorPuzzle"); });
	}
	else {
		mirror->SetTexture(assets->GetTexture(Textures::COMPLETE_MIRROR));
		mirror->ResetCallbacks();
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

	Rectangle r = mirror->GetRect();
	ImGui::DragFloat("x", &r.x, 1.0f);
	ImGui::DragFloat("y", &r.y, 1.0f);
	ImGui::DragFloat("ancho", &r.width, 1.0f, 10.0f, 1280.0f);
	ImGui::DragFloat("alto", &r.height, 1.0f, 10.0f, 720.0f);
	mirror->SetRect(r);
}