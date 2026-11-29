#include "AudioManager.h"
#include "AssetManager.h"

#include <string.h>
#include <assert.h>
#include <cmath>

AudioManager* AudioManager::_instance = nullptr;

void AudioManager::Init() {
    InitAudioDevice();
    assert(IsAudioDeviceReady());
    SetGlobalVolume(1.0f);

    //---Cargar canciones (para que no tarde en hacerlo en las escenas)
    AssetManager::Instance()->GetMusic(Musics::MENU);
    AssetManager::Instance()->GetMusic(Musics::PLAZA_Y_CALLEJONES);
    AssetManager::Instance()->GetMusic(Musics::BAR);
}

void AudioManager::Release() {
    CloseAudioDevice();
    if (_instance != nullptr) delete _instance;

    _instance = nullptr;
}

AudioManager* AudioManager::Instance() {
    if (_instance == nullptr) _instance = new AudioManager;
    return _instance;
}

void AudioManager::PlayMusic(Music music, float volume) {
    if (IsMusicStreamPlaying(music)) return;
    //StopMusicStream(music);

    SetVolumeMusic(music, volume);
    PlayMusicStream(music);
}

void AudioManager::StopMusic(Music music) {
    PauseMusicStream(music);
}

void AudioManager::UpdateMusic(Music music) {
    if (IsMusicStreamPlaying(music)) UpdateMusicStream(music);
}

void AudioManager::ResumeMusic(Music music) {
    ResumeMusicStream(music);
}

void AudioManager::ResetMusic(Music music) {
    StopMusicStream(music);
}

void AudioManager::SetVolumeMusic(Music music, float volume) {
    SetMusicVolume(music, volume);
}

void AudioManager::PlaySound(Sound sound, float volume) {
    if (IsSoundPlaying(sound))
        ::StopSound(sound);

    SetVolumeSound(sound, volume);
    ::PlaySound(sound);
}

void AudioManager::StopSound(Sound sound) {
    ::StopSound(sound);
}

void AudioManager::ResumeSound(Sound sound) {
    ::ResumeSound(sound);
}

void AudioManager::ResetSound(Sound sound) {
    StopSound(sound);
}

bool AudioManager::IsPlayingSound(Sound sound) {
    return IsSoundPlaying(sound);
}

bool AudioManager::IsPlayingMusic(Music music) {
    return IsMusicStreamPlaying(music);
}

void AudioManager::SetVolumeSound(Sound sound, float volume) {
    SetSoundVolume(sound, volume);
}

void AudioManager::SetPanSound(Sound sound, float pan) {
    SetSoundPan(sound, pan);
}

void AudioManager::SetGlobalVolume(float volume) {
    SetMasterVolume(volume);
}

float AudioManager::GetGlobalVolume() {
    return GetMasterVolume();
}

void AudioManager::CrossfadeTo(Music next, float seconds)
{
    // Misma pista que ya suena o que ya esta entrando: no reiniciar
    if (_hasCur && !_fading && _cur.stream.buffer == next.stream.buffer) return;
    if (_fading && _next.stream.buffer == next.stream.buffer) return;

    // Si pedimos otra pista a mitad de un fundido, cortamos la que salia
    if (_fading) {
        if (_hasCur) StopMusicStream(_cur);
        _cur = _next;
        _hasCur = true;
    }

    _next = next;
    SetMusicVolume(_next, 0.f);
    PlayMusicStream(_next);
    _fadeT = 0.f;
    _fadeDur = fmaxf(0.01f, seconds);
    _fading = true;
}

void AudioManager::Update(float dt)
{
    if (_hasCur) UpdateMusicStream(_cur);

    if (_fading)
    {
        UpdateMusicStream(_next);
        _fadeT += dt;
        float k = fminf(_fadeT / _fadeDur, 1.f);

        // potencia constante: no baja el volumen a mitad del fundido
        if (_hasCur) SetMusicVolume(_cur, cosf(k * PI / 2.f) * musicVolume);
        SetMusicVolume(_next, sinf(k * PI / 2.f) * musicVolume);

        if (k >= 1.f) {
            if (_hasCur) StopMusicStream(_cur);
            _cur = _next;
            _hasCur = true;
            _fading = false;
        }
    }
    else if (_hasCur) {
        // sin fundido, la pista sigue el slider de opciones en vivo
        SetMusicVolume(_cur, musicVolume);
    }
}