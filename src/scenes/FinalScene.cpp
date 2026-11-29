#include "FinalScene.h"
#include "../core/AssetManager.h"
#include "../utilities/GameConstants.h"
#include "../entities/items/door.h"
#include "../entities/items/key.h"
#include "../core/DoorManager.h"
#include "../core/Inventory.h"
#include "../core/DialogueManager.h"
#include "../core/SceneManager.h"
#include "../core/DiaryManager.h"
#include "imgui.h"
#include "raymath.h"


static const std::string FINAL[4] = { Textures::FINAL_1, Textures::FINAL_2, Textures::FINAL_3 ,Textures::FINAL_4 };

void FinalScene::Init()
{
	AssetManager* assets = AssetManager::Instance();
	DoorManager* dm = DoorManager::Instance();

	m_font = assets->GetFont(Fonts::MAIN);
	_pared.SetTexture(AssetManager::Instance()->GetTexture(Textures::WALL));
	_pared.SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	_pared.SetTint(DARKGRAY);

	_bufon.SetTexture(assets->GetTexture(Textures::BUFON));
	_bufon.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });

	_finalCinematics.resize(sizeof(FINAL) / sizeof(FINAL[0]));
	for (size_t i = 0; i < std::size(FINAL);i++)
	{
		_finalCinematics[i].SetTexture(assets->GetTexture(FINAL[i]));
		_finalCinematics[i].SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	}

}

void FinalScene::OnEnter()
{
	_onCinematic = true;
	_elapsedT = 0.f;
}

void FinalScene::Update(float dt)
{
	Scene::Update(dt);

	if (_onCinematic) {
		_elapsedT += dt;

		if (_elapsedT >= _CINEMATIC_DURATION) {
			_elapsedT = 0.f;
			idx++;

			if (idx >= std::size(FINAL)) {
				idx = std::size(FINAL) - 1;
				_onCinematic = false;
			}
		}
		return;
	}

	if (!SceneManager::Instance()->IsFading() && !textOpened) {
		textOpened = true;
		finished = true;
		DialogueManager::Instance()->OpenText(FileName::BUFON_FINAL_1);
	}

	if (!DialogueManager::Instance()->isActive() && finished) {
		SceneManager::Instance()->ChangeScene("Menu");
	}
}

void FinalScene::OnExit()
{
	DialogueManager::Instance()->CloseAll();

	_onCinematic = true;
	_elapsedT = 0.f;
	idx = 0;
	textOpened = false;
	finished = false;
}

void FinalScene::Draw()
{
	if (_onCinematic) {
		_finalCinematics[idx].Draw();

		float a = 0.f;
		if (_elapsedT < kCinematicFade)
			a = 1.f - _elapsedT / kCinematicFade; // fade in
		else if (_elapsedT > _CINEMATIC_DURATION - kCinematicFade)
			a = (_elapsedT - (_CINEMATIC_DURATION - kCinematicFade)) / kCinematicFade; // fade out

		a = Clamp(a, 0.f, 1.f);
		DrawRectangle(0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight,
			Color{ 0, 0, 0, (unsigned char)(a * 255.f) });
	}
	else {
		_pared.Draw();
	}

	Scene::Draw();

	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::BUFON_FINAL_1 || act == FileName::BUFON_FINAL_2 ||
		act == FileName::BUFON_FINAL_3 || act == FileName::BUFON_FINAL_4) {
		_bufon.Draw();
	}

}

void FinalScene::Release()
{
	_finalCinematics.clear();
	//el window ya lo registra y se encarga el create
}

void FinalScene::DrawDebugUI()
{

}