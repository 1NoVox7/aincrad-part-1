// AINCRAD - Floating Frontier (Floor 01)
// Native C++ prototype built with raylib.
// Controls: WASD / Arrow keys to move, E or Enter to interact.

#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <initializer_list>

namespace {
constexpr int SCREEN_W = 960;
constexpr int SCREEN_H = 600;
constexpr float PI_F = 3.14159265358979323846f;

struct Actor {
    Vector2 position{};
};

struct Crystal {
    Vector2 position{};
    bool collected = false;
};

struct Game {
    Actor player{{180.0f, 410.0f}};
    Actor guide{{300.0f, 380.0f}};
    Vector2 portal{810.0f, 300.0f};
    std::vector<Crystal> crystals{
        {{440.0f, 330.0f}, false},
        {{600.0f, 445.0f}, false},
        {{720.0f, 255.0f}, false}
    };
    int shards = 0;
    bool started = false;
    bool complete = false;
    std::string speaker;
    std::string dialogue;
    float dialogueTimer = 0.0f;
};

Color RGB(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255) {
    return Color{r, g, b, a};
}

void DrawPolygon(std::initializer_list<Vector2> points, Color color) {
    if (points.size() < 3) return;
    std::vector<Vector2> vertices(points);
    Vector2 center{0.0f, 0.0f};
    for (const Vector2& p : vertices) {
        center.x += p.x;
        center.y += p.y;
    }
    center.x /= static_cast<float>(vertices.size());
    center.y /= static_cast<float>(vertices.size());

    for (std::size_t i = 0; i < vertices.size(); ++i) {
        DrawTriangle(center, vertices[i], vertices[(i + 1) % vertices.size()], color);
    }
}

void DrawCloud(float x, float y, float scale, float alpha = 1.0f) {
    const Color cloud = Fade(WHITE, alpha);
    DrawEllipse(static_cast<int>(x), static_cast<int>(y), 58.0f * scale, 18.0f * scale, cloud);
    DrawEllipse(static_cast<int>(x - 32.0f * scale), static_cast<int>(y + 4.0f * scale),
                30.0f * scale, 14.0f * scale, cloud);
    DrawEllipse(static_cast<int>(x + 30.0f * scale), static_cast<int>(y + 3.0f * scale),
                34.0f * scale, 16.0f * scale, cloud);
}

void DrawTree(float x, float y, float scale = 1.0f) {
    DrawEllipse(static_cast<int>(x), static_cast<int>(y + 7.0f * scale),
                12.0f * scale, 5.0f * scale, RGB(68, 116, 90));
    DrawPolygon({{x - 2.0f * scale, y - 4.0f * scale},
                 {x, y - 35.0f * scale},
                 {x + 3.0f * scale, y - 4.0f * scale}}, RGB(121, 86, 56));
    DrawEllipse(static_cast<int>(x), static_cast<int>(y - 27.0f * scale),
                14.0f * scale, 19.0f * scale, RGB(57, 125, 98));
    DrawEllipse(static_cast<int>(x - 7.0f * scale), static_cast<int>(y - 20.0f * scale),
                9.0f * scale, 12.0f * scale, RGB(85, 147, 106));
}

void DrawSky(float time) {
    DrawRectangleGradientV(0, 0, SCREEN_W, SCREEN_H, RGB(139, 201, 232), RGB(243, 233, 209));
    DrawCircleGradient(730, 105, 105.0f, Fade(RGB(255, 249, 220), 0.45f), Fade(RGB(255, 249, 220), 0.0f));

    float cloudX1 = std::fmod(time * 15.0f, 1200.0f) - 80.0f;
    float cloudX2 = 900.0f - std::fmod(time * 9.0f, 1200.0f);
    DrawCloud(cloudX1, 150.0f, 0.9f, 0.55f);
    DrawCloud(360.0f, 95.0f, 0.7f, 0.48f);
    DrawCloud(850.0f, 200.0f, 1.05f, 0.45f);
    DrawCloud(cloudX2, 390.0f, 1.1f, 0.38f);

    DrawPolygon({{0, 340}, {72, 300}, {122, 315}, {180, 277}, {248, 318},
                 {310, 305}, {370, 350}, {320, 405}, {0, 420}}, RGB(154, 185, 193));
    DrawPolygon({{590, 345}, {650, 286}, {700, 310}, {770, 265}, {820, 302},
                 {910, 288}, {960, 330}, {960, 405}, {630, 412}}, RGB(157, 187, 193));
}

void DrawDistantTower() {
    DrawPolygon({{420, 295}, {465, 225}, {485, 240}, {520, 160}, {540, 245},
                 {566, 255}, {594, 320}}, Fade(RGB(120, 153, 165), 0.74f));
    DrawPolygon({{456, 244}, {469, 153}, {485, 124}, {502, 156}, {514, 250}},
                Fade(RGB(98, 127, 145), 0.82f));
    DrawEllipse(485, 151, 25, 8, RGB(212, 224, 217));
    DrawRectangle(480, 174, 5, 34, RGB(244, 224, 173));
    DrawRectangle(500, 185, 4, 24, RGB(244, 224, 173));
}

void DrawIsland() {
    DrawEllipse(485, 506, 500, 80, Fade(RGB(100, 140, 145), 0.65f));
    DrawPolygon({{0, 340}, {95, 318}, {180, 330}, {270, 292}, {370, 308},
                 {480, 280}, {590, 300}, {690, 278}, {790, 307}, {900, 292},
                 {960, 325}, {960, 448}, {870, 480}, {780, 514}, {670, 536},
                 {550, 551}, {410, 548}, {280, 526}, {150, 488}, {42, 436}}, RGB(66, 107, 88));
    DrawPolygon({{0, 340}, {95, 318}, {180, 330}, {270, 292}, {370, 308},
                 {480, 280}, {590, 300}, {690, 278}, {790, 307}, {900, 292},
                 {960, 325}, {960, 380}, {860, 400}, {760, 415}, {650, 428},
                 {540, 435}, {420, 430}, {300, 414}, {180, 400}, {70, 380}}, RGB(119, 169, 110));

    for (int i = 0; i < 135; ++i) {
        const int x = (i * 83) % 950;
        const int y = 315 + ((i * 47) % 120);
        DrawRectangle(x, y, 2 + (i % 3), 2, (i % 3) ? Fade(RGB(164, 199, 122), 0.53f)
                                                        : Fade(RGB(217, 213, 139), 0.53f));
    }

    // Winding pale path, drawn as connected thick line segments.
    const Color path = RGB(201, 184, 140);
    const Color pathEdge = RGB(232, 217, 180);
    const Vector2 p[] = {{140, 455}, {205, 430}, {280, 408}, {340, 430},
                         {405, 414}, {445, 400}, {500, 372}, {550, 356},
                         {610, 375}, {680, 350}, {760, 322}};
    for (int i = 0; i < 10; ++i) {
        DrawLineEx(p[i], p[i + 1], 34.0f, path);
        DrawLineEx(p[i], p[i + 1], 2.0f, pathEdge);
    }

    DrawTree(90, 354, 0.9f); DrawTree(160, 365, 0.72f);
    DrawTree(220, 335, 0.8f); DrawTree(360, 321, 0.7f);
    DrawTree(520, 314, 0.7f); DrawTree(650, 335, 0.8f);
    DrawTree(875, 332, 0.85f); DrawTree(880, 388, 0.65f);
    DrawTree(110, 430, 0.7f);

    for (int i = 0; i < 42; ++i) {
        const int x = (i * 127) % 940;
        const int y = 335 + (i * 31) % 105;
        DrawCircle(x, y, 2.3f, (i % 2) ? RGB(255, 242, 198) : RGB(217, 234, 250));
    }
}

void DrawAirship(float time) {
    const float x = 160.0f + std::sin(time * 0.35f) * 10.0f;
    const float y = 175.0f + std::sin(time * 0.7f) * 5.0f;
    DrawEllipse(static_cast<int>(x), static_cast<int>(y - 60), 59, 78, RGB(171, 132, 104));
    for (int i = -2; i <= 2; ++i) {
        DrawEllipseLines(static_cast<int>(x), static_cast<int>(y - 60), 58.0f,
                         20.0f + i * 10.0f, RGB(228, 201, 158));
    }
    for (float offset : {-35.0f, 0.0f, 35.0f}) {
        DrawLineEx({x + offset, y - 4}, {x + offset * 0.7f, y + 38}, 2.0f, RGB(112, 85, 63));
    }
    DrawPolygon({{x - 75, y + 32}, {x - 47, y + 15}, {x + 45, y + 15},
                 {x + 76, y + 34}, {x + 55, y + 55}, {x - 51, y + 55}}, RGB(119, 91, 67));
    DrawPolygon({{x - 63, y + 31}, {x - 35, y + 21}, {x + 35, y + 21},
                 {x + 60, y + 34}, {x + 34, y + 43}, {x - 43, y + 43}}, RGB(195, 155, 104));
    DrawRectangle(static_cast<int>(x - 12), static_cast<int>(y + 23), 24, 3, RGB(232, 215, 173));
    DrawLineEx({x - 65, y + 29}, {x - 112, y + 10}, 4, RGB(128, 99, 71));
    DrawLineEx({x + 65, y + 29}, {x + 113, y + 10}, 4, RGB(128, 99, 71));
}

void DrawPortal(Vector2 portal, float time) {
    const float pulse = 1.0f + std::sin(time * 4.0f) * 0.06f;
    DrawEllipse(static_cast<int>(portal.x), static_cast<int>(portal.y + 45), 37, 9, Fade(RGB(117, 220, 229), 0.53f));
    DrawEllipse(static_cast<int>(portal.x), static_cast<int>(portal.y), 23.0f * pulse, 42.0f * pulse, Fade(RGB(114, 232, 245), 0.23f));
    DrawEllipseLines(static_cast<int>(portal.x), static_cast<int>(portal.y), 23.0f * pulse, 42.0f * pulse, RGB(180, 245, 242));
    DrawEllipseLines(static_cast<int>(portal.x), static_cast<int>(portal.y), 31, 51, RGB(232, 213, 155));
    DrawText("SKY GATE", static_cast<int>(portal.x) - MeasureText("SKY GATE", 11) / 2,
             static_cast<int>(portal.y + 67), 11, RGB(36, 67, 75));
}

void DrawCrystal(const Crystal& crystal, float time) {
    if (crystal.collected) return;
    const float y = crystal.position.y + std::sin(time * 3.0f + crystal.position.x) * 4.0f;
    DrawCircleV({crystal.position.x, y + 1}, 18, Fade(RGB(113, 239, 255), 0.12f));
    DrawPolygon({{crystal.position.x, y - 16}, {crystal.position.x + 10, y - 4},
                 {crystal.position.x + 6, y + 13}, {crystal.position.x - 5, y + 13},
                 {crystal.position.x - 10, y - 4}}, RGB(113, 228, 241));
    DrawPolygon({{crystal.position.x, y - 16}, {crystal.position.x, y + 10},
                 {crystal.position.x - 5, y + 13}, {crystal.position.x - 10, y - 4}}, RGB(216, 255, 255));
    DrawEllipse(static_cast<int>(crystal.position.x), static_cast<int>(y + 18), 15, 4, Fade(RGB(176, 248, 250), 0.4f));
}

void DrawGuide(Vector2 position) {
    const float x = position.x, y = position.y;
    DrawEllipse(static_cast<int>(x), static_cast<int>(y + 19), 17, 6, Fade(RGB(41, 75, 67), 0.65f));
    DrawPolygon({{x - 10, y - 3}, {x + 10, y - 3}, {x + 14, y + 18}, {x - 14, y + 18}}, RGB(230, 214, 178));
    DrawPolygon({{x - 8, y + 1}, {x + 8, y + 1}, {x + 3, y + 18}, {x - 3, y + 18}}, RGB(98, 138, 135));
    DrawCircleV({x, y - 12}, 8, RGB(239, 205, 166));
    DrawCircleSector({x, y - 15}, 9, 180, 360, 12, RGB(83, 109, 114));
    DrawText("!", static_cast<int>(x - 4), static_cast<int>(y - 42), 16, RGB(255, 241, 189));
    DrawText("WAYFARER", static_cast<int>(x) - MeasureText("WAYFARER", 11) / 2,
             static_cast<int>(y + 34), 11, RGB(41, 68, 76));
}

void DrawPlayer(Vector2 position) {
    const float x = position.x, y = position.y;
    DrawEllipse(static_cast<int>(x), static_cast<int>(y + 18), 16, 6, Fade(RGB(41, 75, 67), 0.65f));
    DrawPolygon({{x - 8, y - 1}, {x + 8, y - 1}, {x + 13, y + 18}, {x - 12, y + 18}}, RGB(57, 126, 158));
    DrawPolygon({{x - 5, y + 2}, {x + 5, y + 2}, {x + 3, y + 17}, {x - 3, y + 17}}, RGB(229, 211, 164));
    DrawCircleV({x, y - 11}, 8, RGB(239, 201, 164));
    DrawCircleSector({x, y - 14}, 9, 180, 360, 12, RGB(49, 75, 100));
    DrawRectangle(static_cast<int>(x - 1), static_cast<int>(y - 2), 2, 17, RGB(244, 217, 143));
}

void DrawTextCentered(const char* text, int y, int fontSize, Color color) {
    DrawText(text, (SCREEN_W - MeasureText(text, fontSize)) / 2, y, fontSize, color);
}

void DrawHUD(const Game& game) {
    DrawRectangleRounded({14, 14, 420, 76}, 0.18f, 8, Fade(RGB(13, 28, 39), 0.86f));
    DrawRectangleRoundedLines({14, 14, 420, 76}, 0.18f, 8, Fade(RGB(216, 193, 138), 0.55f));
    DrawText("FLOOR 01  -  THE VERDANT STEPPE", 28, 25, 10, RGB(231, 199, 125));
    DrawText("A Light in the Sky", 28, 42, 19, RGB(247, 244, 233));
    std::string quest = game.complete ? "The Sky Gate is awake. The adventure awaits." :
        (game.shards == 3 ? "Return to the Sky Gate." : "Find the " + std::to_string(3 - game.shards) + " remaining memory shard(s).");
    DrawText(quest.c_str(), 28, 68, 10, RGB(184, 200, 207));

    DrawRectangleRounded({804, 14, 142, 76}, 0.18f, 8, Fade(RGB(13, 28, 39), 0.86f));
    DrawRectangleRoundedLines({804, 14, 142, 76}, 0.18f, 8, Fade(RGB(216, 193, 138), 0.55f));
    const std::string count = std::to_string(game.shards) + " / 3";
    DrawText(count.c_str(), 822, 23, 27, RGB(242, 225, 185));
    DrawText("MEMORY SHARDS", 822, 59, 10, RGB(242, 225, 185));
}

void DrawDialogue(const Game& game) {
    if (game.dialogueTimer <= 0.0f || game.dialogue.empty()) return;
    DrawRectangleRounded({150, 485, 660, 94}, 0.12f, 8, Fade(RGB(12, 25, 36), 0.95f));
    DrawRectangleRoundedLines({150, 485, 660, 94}, 0.12f, 8, RGB(217, 189, 120));
    DrawText(game.speaker.c_str(), 170, 499, 18, RGB(231, 199, 125));
    DrawText(game.dialogue.c_str(), 170, 527, 13, RGB(232, 237, 240));
}

void ShowMessage(Game& game, const std::string& speaker, const std::string& line) {
    game.speaker = speaker;
    game.dialogue = line;
    game.dialogueTimer = 5.0f;
}

void UpdateHUD(Game&) {
    // The HUD is drawn directly from Game state each frame.
}

void Interact(Game& game) {
    if (!game.started) return;
    const float guideDistance = Vector2Distance(game.player.position, game.guide.position);
    const float portalDistance = Vector2Distance(game.player.position, game.portal);

    if (guideDistance < 58.0f) {
        if (game.shards < 3) {
            ShowMessage(game, "Wayfarer", "Three memories are scattered across this meadow. Gather their light, then visit the Sky Gate.");
        } else {
            ShowMessage(game, "Wayfarer", "You found them all. The gate remembers your name now. Go on, traveller!");
        }
        return;
    }

    if (portalDistance < 70.0f) {
        if (game.shards < 3) {
            const int remaining = 3 - game.shards;
            ShowMessage(game, "Sky Gate", "The arch is quiet. It needs " + std::to_string(remaining) +
                        " more memory shard" + (remaining == 1 ? "" : "s") + " to awaken.");
        } else {
            game.complete = true;
            UpdateHUD(game);
            ShowMessage(game, "Sky Gate", "The light returns! Floor 01 is open to you. This is only the beginning.");
        }
        return;
    }

    ShowMessage(game, "", "There is nothing to interact with nearby.");
}

void UpdateGame(Game& game, float dt) {
    if (!game.started) return;

    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) direction.x -= 1.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) direction.x += 1.0f;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) direction.y -= 1.0f;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) direction.y += 1.0f;

    if (Vector2Length(direction) > 0.0f) {
        direction = Vector2Normalize(direction);
        game.player.position.x += direction.x * 125.0f * dt;
        game.player.position.y += direction.y * 125.0f * dt;
    }

    game.player.position.x = std::clamp(game.player.position.x, 35.0f, 925.0f);
    game.player.position.y = std::clamp(game.player.position.y, 240.0f, 515.0f);

    for (Crystal& crystal : game.crystals) {
        if (!crystal.collected && Vector2Distance(game.player.position, crystal.position) < 23.0f) {
            crystal.collected = true;
            ++game.shards;
            ShowMessage(game, "Memory Shard", "A fragment of the island's memory joins your collection.");
        }
    }

    if (game.dialogueTimer > 0.0f) game.dialogueTimer -= dt;
}

void DrawStartScreen() {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(RGB(9, 25, 38), 0.50f));
    DrawRectangleRounded({250, 145, 460, 310}, 0.08f, 12, Fade(RGB(11, 27, 39), 0.93f));
    DrawRectangleRoundedLines({250, 145, 460, 310}, 0.08f, 12, Fade(RGB(230, 200, 124), 0.75f));
    DrawTextCentered("A NEW WORLD ABOVE THE CLOUDS", 185, 10, RGB(231, 199, 125));
    DrawTextCentered("AINCRAD", 225, 48, RGB(243, 223, 174));
    DrawTextCentered("Explore the first floating meadow, speak with the", 298, 14, RGB(199, 212, 217));
    DrawTextCentered("Wayfarer, and gather the lost memories to awaken", 320, 14, RGB(199, 212, 217));
    DrawTextCentered("the Sky Gate.", 342, 14, RGB(199, 212, 217));
    DrawRectangleRounded({365, 382, 230, 43}, 0.5f, 12, RGB(224, 194, 128));
    DrawTextCentered("ENTER THE FRONTIER", 396, 12, RGB(27, 40, 48));
}

} // namespace

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "AINCRAD - Floating Frontier Prototype");
    SetTargetFPS(60);

    Game game;
    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        const float time = static_cast<float>(GetTime());

        if (!game.started) {
            const Rectangle startButton{365, 382, 230, 43};
            if (IsKeyPressed(KEY_ENTER) ||
                (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), startButton))) {
                game.started = true;
                ShowMessage(game, "Wayfarer", "Welcome to the Verdant Steppe. The floating world is yours to explore.");
            }
        } else {
            if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ENTER)) Interact(game);
            UpdateGame(game, dt);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawSky(time);
        DrawDistantTower();
        DrawAirship(time);
        DrawIsland();
        DrawPortal(game.portal, time);
        for (const Crystal& crystal : game.crystals) DrawCrystal(crystal, time);
        DrawGuide(game.guide.position);
        DrawPlayer(game.player.position);
        DrawHUD(game);

        if (!game.started) {
            DrawStartScreen();
        } else {
            DrawDialogue(game);
            DrawRectangleRounded({296, 558, 368, 27}, 0.5f, 8, Fade(RGB(13, 28, 39), 0.84f));
            DrawTextCentered("WASD / ARROWS: MOVE     E: INTERACT", 566, 10, RGB(233, 225, 208));
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
