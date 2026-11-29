#pragma once
#include "../GameObject.h"
#include "../../core/AssetManager.h"
#include "../../core/SceneManager.h"
#include "../../core/AudioManager.h"

class Door : public Clickable
{
public:

	Door() : Clickable()
	{
		AddClickDialogue(FileName::LOCKED_DOOR);
	}

	void SetScene(std::string scene) { _scene = scene; }
	void SetCurrentScene(std::string scene) { currentScene = scene; }

	void SetOpenTex(Texture t){
		openTex = t;
	}

	void OpenDoor() {
		if (openTex.id == 0) {
			openTex = AssetManager::Instance()->GetTexture(Textures::OPENED_DOOR);
		}
		ResetCallbacks();
		AddCallback([this]() {
			SceneManager::Instance()->ChangeScene(_scene);
			});
		AudioManager::Instance()->PlaySound(AssetManager::Instance()->GetSound(Sounds::OPEN_DOOR));
		SetTexture(openTex);
	}

	std::string GetScene() { return currentScene; }

private:
	Texture openTex{};
	std::string _scene;
	std::string currentScene;
};