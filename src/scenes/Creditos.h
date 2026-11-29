#pragma once
#include "Scene.h"
class Creditos :
	public Scene
{
public:
	Creditos(std::string name) : Scene(name) {}
	void Init() override;
	void Draw() override;
	void Update(float dt) override;
	void OnEnter() override;
	void OnExit() override;
private:
	int _pagina = 0;
	bool _pendiente = false;
	void irAPagina(int p);

	Texture2D _background{};
	Rectangle _backgroundHS{};
	Sound _clickSound{};
	Font m_font{};
};

