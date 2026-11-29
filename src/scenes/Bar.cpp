#include "Bar.h"
#include "../core/AssetManager.h"
#include "../core/AudioManager.h"
#include "../core/SceneManager.h"
#include "../core/DiaryManager.h"
#include "../entities/Button.h"

void Bar::Init()
{
	//---Sonidos
	_handsTickSFX = AssetManager::Instance()->GetSound(Sounds::CLICK);
	//---Texturas
	Texture2D btnTex = AssetManager::Instance()->GetTexture(Textures::BUTON1);
	_backgroundHS = { 0, 0, GameConstants::kScreenWidth, GameConstants::kScreenHeight };
	_background = AssetManager::Instance()->GetTexture(Textures::BACKGROUND_BAR);
	//---Fuentes
	Font font = AssetManager::Instance()->GetFont(Fonts::MAIN); //Simplemente para poder definir los hovers en las constructoras de los botones

	_clock = Create<Clickable>();
	_bigHand = Create<GameObject>();
	_smallHand = Create<GameObject>();

	// creado en el centro y ya cuando este la escena dibujada con el reloj se traslada y escala al lugar
	const float posY = 240.f;
	const float posX = GameConstants::kScreenWidth - 310.f;

	auto* asset = AssetManager::Instance();
	const float wClock = 220.f;
	const float hClock = 220.f;
	const float wBigHand = 13.f;
	const float hBigHand = 70.f;
	const float wSMHand = 11.f;
	const float hSMHand = 42.f;

	_clock->Configure(asset->GetTexture(Textures::CLOCK), posX - (wClock / 2.f), posY - (hClock / 2.f), wClock, hClock);
	_clock->AddClickDialogue(FileName::RELOJ_1);
	_bigHand->Configure(asset->GetTexture(Textures::HAND), posX - (wBigHand / 2.f), posY - (hBigHand / 2.f), wBigHand, hBigHand, wBigHand / 2.f, hBigHand); //tiene rotacion
	_smallHand->Configure(asset->GetTexture(Textures::HAND), posX - (wSMHand / 2.f), posY - (hSMHand / 2.f), wSMHand, hSMHand, wSMHand / 2.f, hSMHand);
	//Botones por arriba
	const float bottomClockBigHandOffset = posY + (hClock / 2.f) + 35.f; //con un poco de offset
	const float bigBtnWidth = 45.f;
	const float bigBtnHeight = 25.f;
	//---Botones manecilla grande
	Create<Button>("-", Rectangle{ posX - bigBtnWidth, bottomClockBigHandOffset, bigBtnWidth, bigBtnHeight }, [this] {
		AudioManager::Instance()->PlaySound(_handsTickSFX);
		_bigHand->SetRotationOverload(-30.f);
		}, btnTex, BLACK, font, WHITE);
	Create<Button>("+", Rectangle{ posX, bottomClockBigHandOffset, bigBtnWidth, bigBtnHeight }, [this] {
		AudioManager::Instance()->PlaySound(_handsTickSFX);
		_bigHand->SetRotationOverload(30.f);
		}, btnTex, BLACK, font, WHITE);

	//---Botones manecilla pequeña
	const float bottomClockSmallHandOffset = bottomClockBigHandOffset + 25.f;
	const float smallBtnWidth = 30.f;
	const float smallBtnHeight = 18.f;
	Create<Button>("-", Rectangle{ posX - smallBtnWidth, bottomClockSmallHandOffset, smallBtnWidth, smallBtnHeight }, [this] {
		AudioManager::Instance()->PlaySound(_handsTickSFX);
		_smallHand->SetRotationOverload(-30.f);
		}, btnTex, BLACK, font, WHITE);
	Create<Button>("+", Rectangle{ posX, bottomClockSmallHandOffset, smallBtnWidth, smallBtnHeight }, [this] {
		AudioManager::Instance()->PlaySound(_handsTickSFX);
		_smallHand->SetRotationOverload(30.f);
		}, btnTex, BLACK, font, WHITE);

	AssetManager* assets = AssetManager::Instance();

	if (silueta == nullptr){
		silueta = Create<Clickable>();
		silueta->SetTexture(assets->GetTexture(Textures::MAX_SILUETA));
		silueta->FitInside(Rectangle{ 0.0f, 200.0f, 600.0f, 500.0f });
		silueta->AddClickDialogue(FileName::MAX_ESTRELLA_1);
		silueta->AddCallback([]() {
			DiaryManager::Instance()->SetActiveNode(ESPERPENTO, true);
		});
	}

	Clickable* c = Create<Clickable>();
	c->SetRect(Rectangle{250, 50, 400, 200});
	c->AddClickDialogue(FileName::BAR_1);

	_estrella.SetTexture(assets->GetTexture(Textures::MAX));
	_estrella.FitInside(Rectangle{ 660.0f, 230.0f, 500.0f, 350.0f });
}

void Bar::OnEnter() {

	AudioManager::Instance()->CrossfadeTo(AssetManager::Instance()->GetMusic(Musics::BAR), 3.f);

	auto* s = SceneManager::Instance();
	//---*Ejemplo de lo que podemos hacer con items o pjs respecto al reloj*---
	if (s->onDayState()) {
		silueta->SetActive(true);
	}
	else {
		silueta->SetActive(false);
	}
}

void Bar::Update(float dt)
{
	Scene::Update(dt);

	//---*Ejemplo de lo que podemos hacer con items o pjs respecto al reloj*---
	const float r = _bigHand->getRotation();
	const float r2 = _smallHand->getRotation();
	if (r == 270.f && r2 == 180.f) { //6 y 45;
		if (SceneManager::Instance()->onDayState()) {
			AudioManager::Instance()->PlaySound(AssetManager::Instance()->GetSound(Sounds::CLOCK_BELL));
			SceneManager::Instance()->ChangeDay(SceneManager::ScheduleState::NIGHT);
			DialogueManager::Instance()->OpenText(FileName::RELOJ_UNLOCKED);
		}
	}
	//------
}

void Bar::OnExit() {
	Scene::OnExit();
}

void Bar::Draw()
{
	DrawTexturePro(_background, { 0, 0, (float)_background.width, (float)_background.height },
		_backgroundHS, { 0, 0 }, 0.0f, WHITE);
	Scene::Draw();

	const std::string& act = DialogueManager::Instance()->GetActive();
	if (act == FileName::MAX_ESTRELLA_1 || act == FileName::MAX_ESTRELLA_2 ||
		act == FileName::MAX_ESTRELLA_3) {
		_estrella.Draw();
	}
}

void Bar::Release()
{

}

void Bar::DrawDebugUI()
{
	ImGui::PushID(0);
	ImGui::Separator();
	ImGui::LabelText("Manecilla Grande", "");
	if (ImGui::Button("-")) {
		_bigHand->SetRotationOverload(-30.f);
	}
	if (ImGui::Button("+")) {
		_bigHand->SetRotationOverload(30.f);
	}
	ImGui::Separator();
	ImGui::PopID();

	ImGui::PushID(1);
	ImGui::LabelText("Manecilla Pequena", "");
	if (ImGui::Button("-")) {
		_smallHand->SetRotationOverload(-30.f);
	}
	if (ImGui::Button("+")) {
		_smallHand->SetRotationOverload(30.f);
	}
	ImGui::Separator();
	ImGui::PopID();
}