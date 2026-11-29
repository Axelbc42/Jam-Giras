#pragma once

#include <functional>
#include <utility>
#include <vector>
#include "Interactuable.h"
#include "GameObject.h"
#include <string>
#include "../core/DialogueManager.h"

class Clickable : public Interactuable
{
public:
	~Clickable() override = default;

	void Update(float dt) override {
		Interactuable::Update(dt);

		// Un clic que avanza o cierra un dialogo no debe volver a abrir el de este objeto.
		// Segun el orden de los Update, DialogueManager puede haber procesado ya el clic
		// (y cerrado el dialogo) antes de que llegue aqui. Por eso se mira tambien si
		// habia dialogo en el frame anterior. Se ignora una observacion antigua
		// (0.2 s) para que no bloquee un clic mucho despues, por ejemplo al volver a la escena.
		const double ahora = GetTime();
		const bool dialogoActivo = DialogueManager::Instance()->isActive();
		const bool habiaDialogo = m_dialogoActivoAntes && (ahora - m_ultimaObservacion) < 0.2;

		m_clicBloqueadoPorDialogo = dialogoActivo || habiaDialogo;

		m_dialogoActivoAntes = dialogoActivo;
		m_ultimaObservacion = ahora;

		if (m_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			OnClick();
	}

	void AddCallback(std::function<void()> f) {
		m_callbacks.push_back(std::move(f));
	}

	void ResetCallbacks() {
		m_callbacks.clear();
	}

	void AddClickDialogue(const std::string& assetName) {
		AddCallback([this, assetName]() {
			if (m_clicBloqueadoPorDialogo)
				return;   // este clic es para avanzar o cerrar el dialogo
			DialogueManager::Instance()->OpenText(assetName);
			});
	}

	virtual void OnClick() {
		if (!m_active)
			return;

		const std::vector<std::function<void()>> copia = m_callbacks;
		for (const auto& f : copia) {
			if (f) f();
		}
	}

private:
	std::vector<std::function<void()>> m_callbacks;

	bool m_clicBloqueadoPorDialogo = false;
	bool m_dialogoActivoAntes = false;
	double m_ultimaObservacion = 0.0;
};