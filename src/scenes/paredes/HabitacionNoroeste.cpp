#include "HabitacionNoroeste.h"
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

void HabitacionNoroeste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });

	if (mirror == nullptr)
	{
		mirror = Create<Clickable>();
		mirror->SetTexture(assets->GetTexture(Textures::COMPLETE_MIRROR));
		mirror->FitInside(Rectangle{ 375.f, 65.f, 500.0f, 350.0f});
	}

}

void HabitacionNoroeste::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	if (SceneManager::Instance()->onDayState()) {
		mirror->ResetCallbacks();
		mirror->SetTexture(assets->GetTexture(Textures::COMPLETE_MIRROR));
		mirror->AddClickDialogue(FileName::MIRROR_DIALOGUE);
	}
	else {
		mirror->ResetCallbacks();
		mirror->SetTexture(assets->GetTexture(Textures::BROKEN_MIRROR));
		mirror->AddCallback([this]() {
			if (DiaryManager::Instance()->IsDiaryCompleted()) {
				SceneManager::Instance()->ChangeScene("MirrorPuzzle");
			}
			else {
				DialogueManager::Instance()->OpenText(FileName::MIRROR_LOCKED);
			}
			});
	}
}

void HabitacionNoroeste::Update(float dt)
{
	Scene::Update(dt);
}

void HabitacionNoroeste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void HabitacionNoroeste::Draw()
{
	_pared.Draw();
	Scene::Draw();

	if (!SceneManager::Instance()->onDayState()) {
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight, { 0, 0, 0, 100 });
	}
}

void HabitacionNoroeste::Release()
{
	//el window ya lo registra y se encarga el create
}

void HabitacionNoroeste::DrawDebugUI()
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