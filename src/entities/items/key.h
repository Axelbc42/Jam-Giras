#pragma once
#include "../Draggable.h"
#include "door.h"
#include <string>

class Key : public Draggable
{
public:
	Key(Door* _door) : door(_door) {
		SetOnDrop([this]() {
			const Rectangle& r = GetRect();
			const Vector2 centro = { r.x + r.width / 2.0f, r.y + r.height / 2.0f };

			// Hay que estar en la escena DONDE ESTA la puerta (door->GetScene() es la escena
			// donde vive, no la de destino). Se compara con la escena ACTUAL del jugador.
			// Sin esto, la llave abre su puerta desde cualquier escena en la que la sueltes
			// sobre ese mismo rectangulo en pantalla.
			const bool enLaEscenaDeLaPuerta =
				SceneManager::Instance()->GetCurrenSceneName() == door->GetScene();

			if (enLaEscenaDeLaPuerta && CheckCollisionPointRec(centro, door->GetRect())) {
				door->OpenDoor();
				SetActive(false);
			}
			else {
				ReturnToStart();
			}
			});
	}

	// Obsoleto: la llave ya no necesita saber en que escena esta. Se deja para no romper
	// las escenas que lo llaman; puedes borrar esas llamadas.
	void SetCurrentScene(const std::string&) {}

private:
	Door* door;
};