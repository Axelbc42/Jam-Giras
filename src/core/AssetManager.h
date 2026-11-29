#pragma once

#include <string>
#include <unordered_map>
#include "raylib.h"

namespace Textures {

	constexpr const char* BACKGROUND_BAR = "backgrounds/Bar.png";
	constexpr const char* BACKGROUND_MENU = "backgrounds/MenuBG.png";

	constexpr const char* BACKGROUND_PLAZA_DIA = "backgrounds/Plaza_day_1k.png";
	constexpr const char* BACKGROUND_PLAZA_NOCHE = "backgrounds/Plaza_night_1k.png";
	constexpr const char* BACKGROUND_FRONT_DIA = "backgrounds/Front_day_1k.png";
	constexpr const char* BACKGROUND_FRONT_NOCHE = "backgrounds/Front_night_1k.png";
	constexpr const char* BACKGROUND_LEFT_DIA = "backgrounds/Left_day_1k.png";
	constexpr const char* BACKGROUND_LEFT_NOCHE = "backgrounds/Left_night_1k.png";
	constexpr const char* BACKGROUND_RIGHT_DIA = "backgrounds/right_day_1k.png";
	constexpr const char* BACKGROUND_RIGHT_NOCHE = "backgrounds/right_night_1k.png";
	constexpr const char* BACKGROUND_BAR_DIA = "backgrounds/Bar_day.png";
	constexpr const char* BACKGROUND_BAR_NOCHE = "backgrounds/Bar_night.png";
	constexpr const char* WALL = "backgrounds/Brick_Wall.png";

	constexpr const char* FINAL_1 = "backgrounds/final_1.png";
	constexpr const char* FINAL_2 = "backgrounds/final_2.png";
	constexpr const char* FINAL_3 = "backgrounds/final_3.png";
	constexpr const char* FINAL_4 = "backgrounds/final_4.png";

	constexpr const char* ITEM_KEY_1 = "objects/key1_small.png";
	constexpr const char* ITEM_KEY_2 = "objects/key2_small.png";
	constexpr const char* CLOSED_DOOR = "backgrounds/Door_night.png";
	constexpr const char* OPENED_DOOR = "backgrounds/Door_open_night.png";
	constexpr const char* CLOCK = "objects/clock.png";
	constexpr const char* HAND = "objects/hand.png";

	constexpr const char* VALLE = "sprites/Valle_Dialogo.png";
	constexpr const char* VALLE_SILUETA = "sprites/Valle_Silueta.png";
	constexpr const char* BUFON = "sprites/Bufon_Dialogo.png";
	constexpr const char* BUFON_SILUETA = "sprites/Bufon_Silueta.png";
	constexpr const char* MAX = "sprites/Max_Dialogo.png";
	constexpr const char* MAX_SILUETA = "sprites/Max_Silueta.png";
	constexpr const char* MURGUIA = "sprites/Murguia_Dialogo.png";
	constexpr const char* MIRGUIA_SILUETA = "sprites/Murguia_Silueta.png";

	constexpr const char* WINDOW = "sprites/window.png";

	constexpr const char* COMPLETE_MIRROR = "sprites/mirror.png";
	constexpr const char* BROKEN_MIRROR = "sprites/brokenMirror.png";

	constexpr const char* MIRROR_1 = "sprites/mirror1.png";
	constexpr const char* MIRROR_2 = "sprites/mirror2.png";
	constexpr const char* MIRROR_3 = "sprites/mirror3.png";
	constexpr const char* MIRROR_4 = "sprites/mirror4.png";
	constexpr const char* MIRROR_5 = "sprites/mirror5.png";
	constexpr const char* MIRROR_6 = "sprites/mirror6.png";
	constexpr const char* MIRRORS[] = { MIRROR_1, MIRROR_2, MIRROR_3, MIRROR_4, MIRROR_5, MIRROR_6 };

	constexpr const char* DIARY_FRAMES = "UI/diary.png";
	constexpr const char* CLOSED_DIARY = "UI/libritoCerrado.png";

	constexpr const char* WHITE_ARROW = "UI/white_arrow.png";
	constexpr const char* CURSOR_DEFAULT = "UI/cursor.png";

	constexpr const char* BUTON1 = "UI/tile_0001.png";
}

namespace Sounds {
	constexpr const char* CLICK = "click1.ogg";
	constexpr const char* OPEN_DOOR = "openDoor.wav";
	constexpr const char* CLOCK_BELL = "Clock_Bell.wav";
	constexpr const char* HOVER = "hover.wav";
}

namespace Musics {
	constexpr const char* MENU = "Menu-Leyenda.ogg";
	constexpr const char* BAR = "Bar-GranVals.ogg";
	constexpr const char* PLAZA_Y_CALLEJONES = "Plaza-Romanza.ogg";

}

namespace Fonts {
	constexpr const char* MAIN = "Abbasy Calligraphy Typeface.ttf";
}

namespace FileName {
	constexpr const char* TUTORIAL = "Tutoriales/Tutorial.txt";
	constexpr const char* TUTEJEMPLO = "Tutoriales/Tutorial2.txt";
	constexpr const char* LOREMIPSUM = "Tutoriales/Lorem.txt";
	constexpr const char* INTRO_1 = "Tutoriales/INTRO_1.txt";
	constexpr const char* INTRO_2 = "Tutoriales/INTRO_2.txt";
	constexpr const char* INTRO_3 = "Tutoriales/INTRO_3.txt";

	//DIALOGOS
	constexpr const char* DIALOGUE_BOX_1 = "Tutoriales/Cuadros de Texto 1.txt";
	constexpr const char* DIALOGUE_BOX_2 = "Tutoriales/Cuadros de Texto 2.txt";
	constexpr const char* PLAZA = "Tutoriales/La Plaza.txt";

	constexpr const char* BUFON_1 = "Dialogos/BUFON_1.txt";
	constexpr const char* BUFON_2 = "Dialogos/BUFON_2.txt";
	constexpr const char* BUFON_3 = "Dialogos/BUFON_3.txt";
	constexpr const char* BUFON_4 = "Dialogos/BUFON_4.txt";
	constexpr const char* BUFON_5 = "Dialogos/BUFON_5.txt";

	constexpr const char* VALLE_1 = "Dialogos/VALLE_1.txt";
	constexpr const char* VALLE_2 = "Dialogos/VALLE_2.txt";
	constexpr const char* VALLE_3 = "Dialogos/VALLE_3.txt";
	constexpr const char* VALLE_4 = "Dialogos/VALLE_4.txt";
	constexpr const char* VALLE_5 = "Dialogos/VALLE_5.txt";

	constexpr const char* MAX_ESTRELLA_1 = "Dialogos/MAX_ESTRELLA_1.txt";
	constexpr const char* MAX_ESTRELLA_2 = "Dialogos/MAX_ESTRELLA_2.txt";
	constexpr const char* MAX_ESTRELLA_3 = "Dialogos/MAX_ESTRELLA_3.txt";

	constexpr const char* MANUEL_MURGUIA_1 = "Dialogos/MANUEL_MURGUIA_1.txt";
	constexpr const char* MANUEL_MURGUIA_2 = "Dialogos/MANUEL_MURGUIA_2.txt";
	constexpr const char* MANUEL_MURGUIA_3 = "Dialogos/MANUEL_MURGUIA_3.txt";

	constexpr const char* FINAL_1 = "Final/FINAL_1.txt";
	constexpr const char* FINAL_2 = "Final/FINAL_2.txt";
	constexpr const char* BUFON_FINAL_1 = "Final/BUFON_FINAL_1.txt";
	constexpr const char* BUFON_FINAL_2 = "Final/BUFON_FINAL_2.txt";
	constexpr const char* BUFON_FINAL_3 = "Final/BUFON_FINAL_3.txt";
	constexpr const char* BUFON_FINAL_4 = "Final/BUFON_FINAL_4.txt";

	//VENTANAS
	constexpr const char* VENTANA_1 = "Ventanas/VENTANA_1.txt";
	constexpr const char* VENTANA_2_1 = "Ventanas/VENTANA_2_1.txt";
	constexpr const char* VENTANA_2_2 = "Ventanas/VENTANA_2_2.txt";
	constexpr const char* VENTANA_3_1 = "Ventanas/VENTANA_3_1.txt";
	constexpr const char* VENTANA_3_2 = "Ventanas/VENTANA_3_2.txt";
	constexpr const char* VENTANA_4 = "Ventanas/VENTANA_4.txt";
	constexpr const char* VENTANA_5 = "Ventanas/VENTANA_5.txt";
	constexpr const char* VENTANA_6 = "Ventanas/VENTANA_6.txt";
	constexpr const char* VENTANA_7 = "Ventanas/VENTANA_7.txt";

	constexpr const char* BAR_1 = "Dialogos/BAR_1.txt";
	constexpr const char* BAR_2 = "Dialogos/BAR_2.txt";
	constexpr const char* BAR_3 = "Dialogos/BAR_3.txt";
	constexpr const char* BAR_4 = "Dialogos/BAR_4.txt";
	constexpr const char* BAR_5 = "Dialogos/BAR_5.txt";
	constexpr const char* BAR_6 = "Dialogos/BAR_6.txt";

	constexpr const char* MIRROR_DIALOGUE = "Dialogos/MIRROR_DIALOGUE.txt";
	constexpr const char* MIRROR_LOCKED = "Dialogos/MIRROR_LOCKED.txt";
	constexpr const char* RELOJ_1 = "Dialogos/RELOJ_1.txt";
	constexpr const char* RELOJ_2 = "Dialogos/RELOJ_2.txt";
	constexpr const char* RELOJ_UNLOCKED = "Dialogos/RELOJ_UNLOCKED.txt";
	constexpr const char* LOCKED_DOOR = "Dialogos/LOCKED_DOOR.txt";

	constexpr const char* ABSURDO_1 = "Dialogos/ABSURDO_1.txt";
	constexpr const char* ABSURDO_2 = "Dialogos/ABSURDO_2.txt";
	constexpr const char* ABSURDO_3 = "Dialogos/ABSURDO_3.txt";

	//Diálogos
	constexpr const char* NPC_1 = "NPC_1.txt";

	//Descrpciones inventario
	constexpr const char* KEY_INFO = "Items/KEY_ITEM_INFO.txt";
	constexpr const char* DIARY_INFO = "Items/DIARY_ITEM_INFO.txt";

	//Descripcioens nodos diario
	constexpr const char* LUCES_DE_BOHEMIA_INFO = "Diario/LUCES_DE_BOHEMIA_INFO.txt";
	constexpr const char* CONTEXTO_INFO = "Diario/CONTEXTO_INFO.txt";
	constexpr const char* ESPERPENTO_INFO = "Diario/ESPERPENTO_INFO.txt";
	constexpr const char* ESPEJOS_INFO = "Diario/ESPEJOS_INFO.txt";
	constexpr const char* CANOURO_INFO = "Diario/CANOURO_INFO.txt";

	//Descripcioens aristas diario
	constexpr const char* ARISTA_0_1 = "Diario/ARISTA_LUCES_DE_BOHEMIA_&_CONTEXTO.txt";
	constexpr const char* ARISTA_0_2 = "Diario/ARISTA_LUCES_DE_BOHEMIA_&_ESPERPENTO.txt";
	constexpr const char* ARISTA_0_3 = "Diario/ARISTA_LUCES_DE_BOHEMIA_&_ESPEJOS.txt";
	constexpr const char* ARISTA_1_4 = "Diario/ARISTA_CANOURO_&_CONTEXTO.txt";
	constexpr const char* ARISTA_2_4 = "Diario/ARISTA_CANOURO_&_ESPERPENTO.txt";
	constexpr const char* ARISTA_2_3 = "Diario/ARISTA_ESPERPENTO_&_ESPEJOS.txt";

	//Creditos
	constexpr const char* CRED_EQUIPO = "Creditos/Equipo.txt";
	constexpr const char* CRED_DOMINIO = "Creditos/Dominio publico.txt";
	constexpr const char* CRED_ASSETS = "Creditos/Assets de terceros.txt";

	//Replicar lo de arriba aqui (para debug)
	const std::string COLECCION_FILES[] = { TUTORIAL ,TUTEJEMPLO ,LOREMIPSUM,DIALOGUE_BOX_1,DIALOGUE_BOX_2,PLAZA };
}

namespace Shaders {
	constexpr const char* BUFON_1 = "Shaders/Granular.glsl";
}


class AssetManager
{
public:
	static AssetManager* Instance();
	static void Release();

	Texture GetTexture(const std::string& name);
	Sound   GetSound(const std::string& name);
	Music   GetMusic(const std::string& name);
	Font    GetFont(const std::string& name);
	Shader GetShader(const std::string& name);
	std::string   GetText(const std::string& name); //todo el contenido

	void UnloadAll();

	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;

private:
	AssetManager();
	~AssetManager() = default;

	static AssetManager* s_instance;

	std::string m_root;      // "assets/", "../assets/"... segun donde se encuentre

	std::unordered_map<std::string, Texture> m_textures;
	std::unordered_map<std::string, Sound>   m_sounds;
	std::unordered_map<std::string, Music>   m_musics;
	std::unordered_map<std::string, Font>    m_fonts;
	std::unordered_map<std::string, Shader>   m_shaders;
	std::unordered_map<std::string, std::string>   m_texts;
};