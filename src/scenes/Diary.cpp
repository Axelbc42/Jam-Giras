#include "Diary.h"
#include "../core/AssetManager.h"
#include "../utilities/GameConstants.h"

#include "raymath.h"

void Diary::Init()
{
    _diaryTexture = AssetManager::Instance()->GetTexture(Textures::DIARY_FRAMES);
    frameW = _diaryTexture.width / FRAMES;
    frameH = _diaryTexture.height;

    _nodeTexture = AssetManager::Instance()->GetTexture(Textures::BUTON1);
    nodes.resize(NUM_NODES);
    for (Node& n : nodes) {
        n.button.SetTexture(_nodeTexture);
        n.button.SetSize(NODE_SIZE, NODE_SIZE);
    }

    //200, 125 punto 0,0
    //550, 575 punto 1,1
    place(LUCES_DE_BOHEMIA, 325, 175);
    place(CONTEXTO,         225, 375);
    place(ESPERPENTO,       375, 350);
    place(ESPEJOS,          500, 325);
    place(CANOURO,          375, 500);

    nodes[LUCES_DE_BOHEMIA].button.AddClickDialogue(FileName::LUCES_DE_BOHEMIA_INFO);
    nodes[CONTEXTO].button.AddClickDialogue(FileName::CONTEXTO_INFO);
    nodes[ESPERPENTO].button.AddClickDialogue(FileName::ESPERPENTO_INFO);
    nodes[ESPEJOS].button.AddClickDialogue(FileName::ESPEJOS_INFO);
    nodes[CANOURO].button.AddClickDialogue(FileName::CANOURO_INFO);

    edges = {
        { LUCES_DE_BOHEMIA, CONTEXTO,           FileName::ARISTA_0_1 },
        { LUCES_DE_BOHEMIA, ESPERPENTO,         FileName::ARISTA_0_2 },
        { LUCES_DE_BOHEMIA, ESPEJOS,            FileName::ARISTA_0_3 },
        { ESPERPENTO,       ESPEJOS,            FileName::ARISTA_2_3 },
        { CANOURO,          CONTEXTO,           FileName::ARISTA_1_4 },
        { CANOURO,          ESPERPENTO,         FileName::ARISTA_2_4 },
    };
}

void Diary::OnEnter() {
    _animationFrame = 0;
    _frameTimer = 0.0f;
    _opening = true;
}

void Diary::Update(float dt)
{
    if (_opening) {
        _frameTimer += dt;
        if (_frameTimer >= FRAME_DURATION) {
            _frameTimer = 0.0f;
            _animationFrame++;
            if (_animationFrame >= FRAMES - 1) {
                _animationFrame = FRAMES - 1;
                _opening = false;
            }
        }
    }
    else
    {
        bool overNode = false;
        for (Node& n : nodes) {
            if (n.active) {
                n.button.Update(dt);
                if (n.button.IsHovered())
                    overNode = true;
            }
        }

        for (const Edge& e : edges) {
            if (nodes[e.nodeA].active || nodes[e.nodeB].active) {
                if (EdgeHovered(e) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !overNode)
                    DialogueManager::Instance()->OpenText(e.text);
            }
        }
    }
    _mouse = GetMousePosition();
}

void Diary::Draw()
{
    Rectangle src = { _animationFrame * frameW, 0.0f, frameW, frameH };
    Rectangle dst = { GameConstants::kScreenWidth * 0.5f - frameW * 0.5f, GameConstants::kScreenHeight * 0.5f - frameH * 0.55f, frameW, frameH };
    DrawTexturePro(_diaryTexture, src, dst, { 0, 0 }, 0.0f, WHITE);

    if (!_opening) {
        for (const Edge& e : edges) {
            if (nodes[e.nodeA].active || nodes[e.nodeB].active) {
                if (EdgeHovered(e) || nodes[e.nodeA].button.IsHovered() || nodes[e.nodeB].button.IsHovered()) {
                    DrawLineEx(Center(e.nodeA), Center(e.nodeB), 5.0f, DARKBROWN);
                }
                else
                    DrawLineEx(Center(e.nodeA), Center(e.nodeB), 3.0f, DARKBROWN);
            }
        }

        for (Node& n : nodes) {
            if (n.active)
                n.button.Draw();
        }
    }
}

void Diary::Release()
{

}

void Diary::DrawDebugUI()
{

}

void Diary::DrawFrame(const Texture& tex, int frame, int frames, ImVec2 size)
{
    float fw = 1.0f / frames;

    ImVec2 uv0(frame * fw, 0.0f);
    ImVec2 uv1((frame + 1) * fw, 1.0f);

    ImGui::Image((ImTextureID)(intptr_t)tex.id, size, uv0, uv1);
}

void Diary::place(NodeId id, float x, float y) {
    nodes[id].pos = { x, y };
    nodes[id].button.SetPosition(x, y);
}

bool Diary::EdgeHovered(const Edge& e) const {
    Vector2 a = Center(e.nodeA);
    Vector2 b = Center(e.nodeB);

    // Proyección del ratón sobre el segmento AB
    Vector2 ab = { b.x - a.x, b.y - a.y };
    float lenSq = ab.x * ab.x + ab.y * ab.y;
    float t = ((_mouse.x - a.x) * ab.x + (_mouse.y - a.y) * ab.y) / lenSq;
    t = Clamp(t, 0.0f, 1.0f);

    Vector2 closest = { a.x + ab.x * t, a.y + ab.y * t };
    return Vector2Distance(_mouse, closest) <= 8.0f;
}
