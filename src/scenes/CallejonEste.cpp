#include "CallejonEste.h"
#include "../core/AssetManager.h"
#include "../core/AudioManager.h"
#include "../core/DialogueManager.h"
#include "../core/SceneManager.h"
#include "../utilities/GameConstants.h"

#include "imgui.h"

void CallejonEste::Init()
{
	Scene::Init();
	AssetManager* assets = AssetManager::Instance();

	if (m_background == nullptr) {
		m_background = Create<GameObject>();
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_RIGHT_DIA));
		m_background->SetRect(Rectangle{ 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight });
	}

	//DialogueManager::Instance()->OpenText(FileName::LOREMIPSUM); //Esto es lo que tiene que llamar al callback
	//DialogueManager::Instance()->OpenText(FileName::TUTEJEMPLO); //Esto es lo que tiene que llamar al callback
	//DialogueManager::Instance()->DontShowAny();
	//Ya lo dibujara Game
}

void CallejonEste::Update(float dt)
{

}

void CallejonEste::OnEnter()
{
	AssetManager* assets = AssetManager::Instance();

	AudioManager::Instance()->CrossfadeTo(AssetManager::Instance()->GetMusic(Musics::PLAZA_Y_CALLEJONES), 3.f);

	if (SceneManager::Instance()->onDayState()) {
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_LEFT_DIA));
	}
	else {
		m_background->SetTexture(assets->GetTexture(Textures::BACKGROUND_LEFT_NOCHE));
	}
}
void CallejonEste::Draw()
{
	Scene::Draw();
}

void CallejonEste::Release()
{
	// Liberar recursos propios de esta escena

}

void CallejonEste::DrawDebugUI()
{

}