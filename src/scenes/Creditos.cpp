#include "Creditos.h"
#include "../core/AssetManager.h"
#include "../core/AudioManager.h"
#include "../core/SceneManager.h"
#include "../core/DialogueManager.h"
#include "../utilities/GameConstants.h"
#include "../entities/Button.h"


static const std::string paginas[4] = { FileName::CRED_ARTE, FileName::CRED_PROG, FileName::CRED_DOMINIO, FileName::CRED_ASSETS };

void Creditos::Init() {
	_clickSound = AssetManager::Instance()->GetSound(Sounds::CLICK);
	_background = AssetManager::Instance()->GetTexture(Textures::BACKGROUND_MENU);
	m_font = AssetManager::Instance()->GetFont(Fonts::MAIN);
	_backgroundHS = { 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight };

	Sound click = _clickSound;
	Color tinta = { 40, 30, 60, 255 };

	Create<Button>("<", Rectangle{ 390, 535, 60, 50 },
		[this, click] { AudioManager::Instance()->PlaySound(click); irAPagina(_pagina - 1); },
		Texture2D{}, tinta, m_font);

	Create<Button>(">", Rectangle{ 830, 535, 60, 50 },
		[this, click] { AudioManager::Instance()->PlaySound(click); irAPagina(_pagina + 1); },
		Texture2D{}, tinta, m_font);

	Vector2 d = MeasureTextEx(m_font, "VOLVER", 34.f, 2.f);
	Create<Button>("VOLVER", Rectangle{ (1280 - d.x) / 2.f, 540, d.x, d.y },
		[click] {
			AudioManager::Instance()->PlaySound(click);
			SceneManager::Instance()->ChangeScene("Menu");
		}, Texture2D{}, tinta, m_font);
}

void Creditos::irAPagina(int p) {
	const int n = sizeof(paginas) / sizeof(paginas[0]);
	_pagina = (p + n) % n;   // circular
	DialogueManager::Instance()->OpenText(paginas[_pagina]);
}

void Creditos::OnEnter() {
	DialogueManager::Instance()->SetCloseOnClick(false);
	_pagina = 0;
	_pendiente = true;       // se abre al terminar el fundido, como el tutorial de la Plaza
}

void Creditos::OnExit() {
	DialogueManager::Instance()->CloseAll();
	DialogueManager::Instance()->SetCloseOnClick(true);
	_pendiente = false;
}

void Creditos::Update(float dt) {
	Scene::Update(dt);
	if (_pendiente && !SceneManager::Instance()->IsFading()) {
		_pendiente = false;
		irAPagina(0);
	}
}

void Creditos::Draw() {
	DrawTexturePro(_background, { 0, 0, (float)_background.width, (float)_background.height },
		_backgroundHS, { 0, 0 }, 0.f, WHITE);
	DrawRectangle(0, 0, 1280, 720, Color{ 250, 248, 242, 200 });
	Scene::Draw();
}