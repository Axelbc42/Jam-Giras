#pragma once
#include "Scene.h"
#include "raylib.h"
#include <functional>
#include "../entities/Button.h"

class MainMenu : public Scene
{
public:
	MainMenu(std::string name) : Scene(name) {}
	void Init() override;
	void Update(float dt) override;
	void Draw() override;
	void DrawDebugUI() override;
	void Release() override;
	void OnEnter() override;
	void SetBotones();
private:
	Texture2D _background{};
	Rectangle _backgroundHS{};
	Sound _clickSound{};
	Font m_font{};
	Color _inkP{};
	Music _music{};

	bool _enOpciones = false;
	Button* _bJugar = nullptr;
	Button* _bOpciones = nullptr;
	Button* _bCreditos = nullptr;
	Button* _bSalir = nullptr;
	Button* _bVolver = nullptr;

	//Por si es texto y no una img
	struct Title {
		const char* _titulo = "GROTESK";
		Vector2 _pos{ 220.f,110.f };
		const float _tSize = 64.f;
		const float _spacing = 4.f;
		Color _colorT = DARKPURPLE;
	};


	Title tData{};
};

