#include "HabitacionNorEste.h"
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

void HabitacionNorEste::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });

	if (_mensaje == nullptr)
	{
		_mensaje = Create<Clickable>();
		_mensaje->SetTexture(assets->GetTexture(Textures::COMPLETE_MIRROR));
		_mensaje->FitInside(Rectangle{ 375.f, 65.f, 500.0f, 350.0f });
		_mensaje->AddClickDialogue(FileName::ABSURDO_1);
		_mensaje->AddCallback([this]() {
			DiaryManager::Instance()->SetActiveNode(ESPEJOS, true);
		});
	}
}

void HabitacionNorEste::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();
}

void HabitacionNorEste::Update(float dt)
{
	Scene::Update(dt);
}

void HabitacionNorEste::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	if (SceneManager::Instance()->onDayState()) {

	}
	else {

	}
}

void HabitacionNorEste::Draw()
{
	_pared.Draw();
	Scene::Draw();
}

void HabitacionNorEste::Release()
{
	//el window ya lo registra y se encarga el create
}

void HabitacionNorEste::DrawDebugUI()
{
	ImGui::Separator();
	ImGui::Text("Plaza");
}