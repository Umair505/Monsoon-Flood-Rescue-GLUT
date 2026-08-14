#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr int WORLD_W = 1200;
constexpr int WORLD_H = 700;
constexpr float PI = 3.14159265358979323846f;
constexpr float GAME_DURATION = 60.0f;

struct Survivor {
    float x;
    float roofY;
    bool rescued;
    bool onboard;
    bool lost;
};

enum class GameState { MENU, PLAYING, WON, GAME_OVER };

GameState gameState = GameState::MENU;
std::vector<Survivor> survivors;

int windowWidth = WORLD_W;
int windowHeight = WORLD_H;
float boatX = 105.0f;
float boatTilt = 0.0f;
float boatBob = 0.0f;
float waterLevel = 172.0f;
float wavePhase = 0.0f;
float rainOffset = 0.0f;
float cloudOffset = 0.0f;
float elapsedSeconds = 0.0f;
float messageTimer = 0.0f;
float lightningTimer = 0.0f;
float lightningFlash = 0.0f;
float difficulty = 1.0f;
int rescuedCount = 0;
int lostCount = 0;
int onboardCount = 0;
int score = 0;
bool paused = false;
bool raining = true;
bool nightMode = false;
bool showHelp = false;
std::string statusMessage = "Move near a survivor and press E";

void color(float r, float g, float b, float a = 1.0f) {
    glColor4f(r, g, b, a);
}

void rectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void circle(float cx, float cy, float radius, int segments = 40) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(segments);
        glVertex2f(cx + std::cos(angle) * radius, cy + std::sin(angle) * radius);
    }
    glEnd();
}

void line(float x1, float y1, float x2, float y2, float width = 2.0f) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void text(float x, float y, const std::string& value, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (unsigned char ch : value) {
        glutBitmapCharacter(font, ch);
    }
}

void centeredText(float y, const std::string& value, void* font = GLUT_BITMAP_HELVETICA_18) {
    int width = 0;
    for (unsigned char ch : value) {
        width += glutBitmapWidth(font, ch);
    }
    text((WORLD_W - static_cast<float>(width)) * 0.5f, y, value, font);
}

void setMessage(const std::string& message) {
    statusMessage = message;
    messageTimer = 3.0f;
}

void requestRedisplay() {
    // A timer can fire once more while FreeGLUT is closing the window.
    // Only request a redraw while a valid current window still exists.
    if (glutGetWindow() != 0) {
        glutPostRedisplay();
    }
}

void resetGame() {
    survivors = {
        {205.0f, 286.0f, false, false, false},
        {388.0f, 326.0f, false, false, false},
        {574.0f, 274.0f, false, false, false},
        {752.0f, 348.0f, false, false, false},
        {916.0f, 304.0f, false, false, false},
    };
    boatX = 105.0f;
    boatTilt = 0.0f;
    waterLevel = 172.0f;
    elapsedSeconds = 0.0f;
    rescuedCount = 0;
    lostCount = 0;
    onboardCount = 0;
    score = 0;
    paused = false;
    raining = true;
    nightMode = false;
    showHelp = false;
    statusMessage = "Move near a survivor and press E";
    messageTimer = 4.0f;
    lightningTimer = 4.0f;
    lightningFlash = 0.0f;
}

void startGame() {
    resetGame();
    gameState = GameState::PLAYING;
}

void drawGradientSky() {
    glBegin(GL_QUADS);
    if (nightMode) {
        color(0.025f, 0.055f, 0.13f);
        glVertex2f(0.0f, 260.0f);
        glVertex2f(WORLD_W, 260.0f);
        color(0.10f, 0.16f, 0.30f);
        glVertex2f(WORLD_W, WORLD_H);
        glVertex2f(0.0f, WORLD_H);
    } else {
        color(0.58f, 0.76f, 0.86f);
        glVertex2f(0.0f, 260.0f);
        glVertex2f(WORLD_W, 260.0f);
        color(0.26f, 0.49f, 0.66f);
        glVertex2f(WORLD_W, WORLD_H);
        glVertex2f(0.0f, WORLD_H);
    }
    glEnd();

    if (nightMode) {
        color(0.93f, 0.95f, 0.74f);
        circle(1060.0f, 610.0f, 36.0f);
        color(0.10f, 0.16f, 0.30f);
        circle(1074.0f, 620.0f, 35.0f);
        color(0.90f, 0.93f, 0.78f);
        for (int i = 0; i < 35; ++i) {
            float x = static_cast<float>((i * 97 + 31) % WORLD_W);
            float y = 410.0f + static_cast<float>((i * 53) % 245);
            circle(x, y, (i % 3 == 0) ? 2.0f : 1.2f, 8);
        }
    } else {
        color(0.96f, 0.83f, 0.39f);
        circle(1050.0f, 610.0f, 42.0f);
        color(1.0f, 0.90f, 0.52f, 0.18f);
        circle(1050.0f, 610.0f, 62.0f);
    }
}

void drawCloud(float x, float y, float scale, bool dark) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    if (dark) {
        color(0.25f, 0.29f, 0.36f);
    } else {
        color(0.82f, 0.87f, 0.90f);
    }
    circle(-38.0f, 0.0f, 28.0f);
    circle(-8.0f, 18.0f, 36.0f);
    circle(28.0f, 7.0f, 31.0f);
    circle(54.0f, -1.0f, 24.0f);
    rectangle(-42.0f, -24.0f, 56.0f, 13.0f);
    glPopMatrix();
}

void drawBackground() {
    drawGradientSky();

    // Far hills.
    glBegin(GL_TRIANGLES);
    color(nightMode ? 0.10f : 0.25f, nightMode ? 0.20f : 0.40f, nightMode ? 0.22f : 0.31f);
    glVertex2f(0.0f, 225.0f); glVertex2f(150.0f, 420.0f); glVertex2f(315.0f, 225.0f);
    glVertex2f(220.0f, 225.0f); glVertex2f(440.0f, 445.0f); glVertex2f(650.0f, 225.0f);
    glVertex2f(540.0f, 225.0f); glVertex2f(755.0f, 410.0f); glVertex2f(920.0f, 225.0f);
    glVertex2f(820.0f, 225.0f); glVertex2f(1030.0f, 430.0f); glVertex2f(1200.0f, 225.0f);
    glEnd();

    drawCloud(std::fmod(100.0f + cloudOffset, 1400.0f) - 120.0f, 585.0f, 1.1f, raining);
    drawCloud(std::fmod(510.0f + cloudOffset * 0.65f, 1420.0f) - 100.0f, 625.0f, 0.82f, raining);
    drawCloud(std::fmod(860.0f + cloudOffset * 0.82f, 1450.0f) - 100.0f, 545.0f, 1.0f, raining);
}

void drawHouse(float centerX, float groundY, float width, float height, int style) {
    float left = centerX - width * 0.5f;
    float right = centerX + width * 0.5f;

    if (style % 3 == 0) color(0.77f, 0.49f, 0.30f);
    else if (style % 3 == 1) color(0.70f, 0.64f, 0.45f);
    else color(0.62f, 0.47f, 0.42f);
    rectangle(left, groundY, right, groundY + height);

    color(0.35f, 0.16f, 0.11f);
    glBegin(GL_TRIANGLES);
    glVertex2f(left - 13.0f, groundY + height);
    glVertex2f(centerX, groundY + height + 66.0f);
    glVertex2f(right + 13.0f, groundY + height);
    glEnd();

    color(0.21f, 0.13f, 0.09f);
    rectangle(centerX - 15.0f, groundY, centerX + 15.0f, groundY + 58.0f);
    color(nightMode ? 0.93f : 0.40f, nightMode ? 0.75f : 0.69f, nightMode ? 0.28f : 0.76f);
    rectangle(left + 13.0f, groundY + 38.0f, left + 39.0f, groundY + 70.0f);
    rectangle(right - 39.0f, groundY + 38.0f, right - 13.0f, groundY + 70.0f);
}

void drawVillage() {
    color(0.24f, 0.40f, 0.20f);
    rectangle(0.0f, 120.0f, WORLD_W, 230.0f);

    drawHouse(205.0f, 135.0f, 118.0f, 85.0f, 0);
    drawHouse(388.0f, 135.0f, 128.0f, 125.0f, 1);
    drawHouse(574.0f, 135.0f, 112.0f, 73.0f, 2);
    drawHouse(752.0f, 135.0f, 130.0f, 147.0f, 0);
    drawHouse(916.0f, 135.0f, 116.0f, 103.0f, 1);

    // Trees partly submerged by the flood.
    for (float x : {70.0f, 500.0f, 1015.0f}) {
        color(0.26f, 0.15f, 0.07f);
        rectangle(x - 7.0f, 135.0f, x + 7.0f, 268.0f);
        color(0.13f, 0.36f, 0.17f);
        circle(x - 21.0f, 280.0f, 32.0f);
        circle(x + 20.0f, 285.0f, 34.0f);
        circle(x, 315.0f, 38.0f);
    }
}

void drawShelter() {
    // Strong concrete stilts keep the shelter safely above the maximum flood level.
    color(0.42f, 0.45f, 0.44f);
    rectangle(1047.0f, waterLevel - 12.0f, 1061.0f, 320.0f);
    rectangle(1148.0f, waterLevel - 12.0f, 1162.0f, 320.0f);
    color(0.62f, 0.66f, 0.63f);
    rectangle(1020.0f, 305.0f, 1190.0f, 324.0f);

    // Raised shelter building.
    color(0.88f, 0.90f, 0.84f);
    rectangle(1032.0f, 324.0f, 1180.0f, 500.0f);
    color(0.76f, 0.12f, 0.13f);
    glBegin(GL_TRIANGLES);
    glVertex2f(1014.0f, 500.0f);
    glVertex2f(1106.0f, 580.0f);
    glVertex2f(1198.0f, 500.0f);
    glEnd();

    // Door, windows and warm emergency lights.
    color(0.18f, 0.28f, 0.33f);
    rectangle(1090.0f, 324.0f, 1124.0f, 413.0f);
    color(nightMode ? 1.0f : 0.38f, nightMode ? 0.80f : 0.68f, nightMode ? 0.25f : 0.78f);
    rectangle(1048.0f, 414.0f, 1080.0f, 455.0f);
    rectangle(1134.0f, 414.0f, 1166.0f, 455.0f);
    color(0.92f, 0.94f, 0.88f);
    line(1064.0f, 414.0f, 1064.0f, 455.0f, 2.0f);
    line(1150.0f, 414.0f, 1150.0f, 455.0f, 2.0f);

    // Signboard and medical symbol.
    color(0.15f, 0.52f, 0.35f);
    rectangle(1046.0f, 463.0f, 1168.0f, 494.0f);
    color(1.0f, 1.0f, 1.0f);
    text(1054.0f, 475.0f, "FLOOD SHELTER", GLUT_BITMAP_HELVETICA_12);
    color(0.90f, 0.12f, 0.14f);
    rectangle(1170.0f, 530.0f, 1182.0f, 565.0f);
    rectangle(1158.0f, 542.0f, 1194.0f, 554.0f);

    // Animated warning lamp.
    float lampGlow = 0.55f + 0.45f * std::sin(wavePhase * 4.0f);
    color(1.0f, 0.62f, 0.08f, lampGlow);
    circle(1107.0f, 513.0f, 8.0f);
    color(1.0f, 0.72f, 0.16f, lampGlow * 0.25f);
    circle(1107.0f, 513.0f, 18.0f);

    // Floating dock and staircase leading to the raised platform.
    color(0.38f, 0.22f, 0.10f);
    rectangle(962.0f, waterLevel + 7.0f, 1038.0f, waterLevel + 19.0f);
    rectangle(973.0f, waterLevel - 24.0f, 982.0f, waterLevel + 20.0f);
    rectangle(1026.0f, waterLevel - 24.0f, 1035.0f, waterLevel + 20.0f);
    color(0.52f, 0.55f, 0.52f);
    for (int i = 0; i < 6; ++i) {
        float stepX = 1025.0f + i * 9.0f;
        float stepY = waterLevel + 21.0f + i * 17.0f;
        rectangle(stepX, stepY, stepX + 36.0f, stepY + 7.0f);
    }
    color(0.30f, 0.33f, 0.32f);
    line(1032.0f, waterLevel + 27.0f, 1082.0f, 315.0f, 3.0f);
    line(1062.0f, waterLevel + 27.0f, 1112.0f, 315.0f, 3.0f);
}

void drawWater() {
    glBegin(GL_QUADS);
    color(nightMode ? 0.05f : 0.08f, nightMode ? 0.20f : 0.37f, nightMode ? 0.31f : 0.55f, 0.96f);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(WORLD_W, 0.0f);
    color(nightMode ? 0.11f : 0.16f, nightMode ? 0.34f : 0.56f, nightMode ? 0.44f : 0.70f, 0.92f);
    glVertex2f(WORLD_W, waterLevel);
    glVertex2f(0.0f, waterLevel);
    glEnd();

    for (int row = 0; row < 6; ++row) {
        float y = waterLevel - 8.0f - row * 29.0f;
        color(0.62f, 0.84f, 0.90f, 0.32f);
        glLineWidth(row == 0 ? 3.0f : 1.3f);
        glBegin(GL_LINE_STRIP);
        for (int x = 0; x <= WORLD_W; x += 10) {
            float wave = std::sin(x * 0.035f + wavePhase + row * 0.8f) * (row == 0 ? 5.0f : 3.0f);
            glVertex2f(static_cast<float>(x), y + wave);
        }
        glEnd();
    }

    // Floating leaves and wood pieces move continuously with the current.
    for (int i = 0; i < 7; ++i) {
        float x = std::fmod(80.0f + i * 193.0f + wavePhase * (8.0f + i), WORLD_W + 90.0f) - 45.0f;
        float y = waterLevel - 36.0f - (i % 3) * 42.0f + std::sin(wavePhase * 1.6f + i) * 4.0f;
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glRotatef(std::sin(wavePhase + i) * 12.0f, 0.0f, 0.0f, 1.0f);
        if (i % 2 == 0) {
            color(0.34f, 0.20f, 0.08f, 0.85f);
            rectangle(-15.0f, -3.0f, 15.0f, 3.0f);
        } else {
            color(0.34f, 0.55f, 0.18f, 0.88f);
            circle(0.0f, 0.0f, 7.0f, 14);
            color(0.19f, 0.34f, 0.10f, 0.88f);
            line(-8.0f, -2.0f, 8.0f, 2.0f, 1.2f);
        }
        glPopMatrix();
    }
}

void drawPerson(float x, float y, bool waving, bool small = false) {
    float s = small ? 0.68f : 1.0f;
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(s, s, 1.0f);
    color(0.56f, 0.31f, 0.18f);
    circle(0.0f, 37.0f, 8.0f);
    color(0.94f, 0.43f, 0.19f);
    rectangle(-7.0f, 5.0f, 7.0f, 30.0f);
    color(0.10f, 0.13f, 0.16f);
    line(-5.0f, 5.0f, -10.0f, -11.0f, 3.0f);
    line(5.0f, 5.0f, 10.0f, -11.0f, 3.0f);
    if (waving) {
        float hand = 7.0f * std::sin(wavePhase * 2.0f);
        line(-5.0f, 24.0f, -18.0f, 37.0f + hand, 3.0f);
        line(5.0f, 24.0f, 18.0f, 39.0f - hand, 3.0f);
    } else {
        line(-5.0f, 24.0f, -15.0f, 12.0f, 3.0f);
        line(5.0f, 24.0f, 15.0f, 12.0f, 3.0f);
    }
    glPopMatrix();
}

void drawSurvivors() {
    for (const Survivor& survivor : survivors) {
        if (!survivor.rescued && !survivor.onboard && !survivor.lost) {
            drawPerson(survivor.x, survivor.roofY + 2.0f, true);
            color(1.0f, 0.92f, 0.30f);
            text(survivor.x - 26.0f, survivor.roofY + 62.0f, "HELP!", GLUT_BITMAP_HELVETICA_12);
        }
    }
}

void drawBoat() {
    float boatY = waterLevel + 22.0f + boatBob;
    glPushMatrix();
    glTranslatef(boatX, boatY, 0.0f);
    glRotatef(boatTilt, 0.0f, 0.0f, 1.0f);
    float pulse = 1.0f + std::sin(wavePhase * 1.5f) * 0.012f;
    glScalef(pulse, pulse, 1.0f);

    // Wake.
    color(0.78f, 0.93f, 0.98f, 0.55f);
    line(-75.0f, -18.0f, -115.0f, -27.0f, 3.0f);
    line(-70.0f, -13.0f, -105.0f, -6.0f, 2.0f);

    // Hull.
    color(0.92f, 0.32f, 0.12f);
    glBegin(GL_POLYGON);
    glVertex2f(-68.0f, 1.0f);
    glVertex2f(72.0f, 1.0f);
    glVertex2f(49.0f, -28.0f);
    glVertex2f(-48.0f, -28.0f);
    glEnd();
    color(0.98f, 0.76f, 0.22f);
    rectangle(-50.0f, 0.0f, 50.0f, 9.0f);

    // Cabin and flag.
    color(0.93f, 0.94f, 0.90f);
    rectangle(-22.0f, 9.0f, 30.0f, 43.0f);
    color(0.22f, 0.55f, 0.72f);
    rectangle(-14.0f, 22.0f, 5.0f, 37.0f);
    rectangle(10.0f, 22.0f, 24.0f, 37.0f);
    color(0.20f, 0.20f, 0.20f);
    line(31.0f, 42.0f, 31.0f, 75.0f, 2.0f);
    color(0.12f, 0.55f, 0.30f);
    glBegin(GL_TRIANGLES);
    glVertex2f(32.0f, 74.0f); glVertex2f(32.0f, 56.0f); glVertex2f(57.0f, 65.0f);
    glEnd();

    for (int i = 0; i < onboardCount; ++i) {
        drawPerson(-30.0f + i * 24.0f, 15.0f, false, true);
    }
    glPopMatrix();
}

void drawRain() {
    if (!raining) return;

    // Thick rain streaks are quads instead of thin GL lines, so they stay visible
    // on every graphics driver. Positive wrapping prevents rain disappearing later.
    glBegin(GL_QUADS);
    for (int i = 0; i < 320; ++i) {
        int layer = i % 3;
        float speed = 0.72f + layer * 0.20f;
        float x = static_cast<float>((i * 67 + layer * 29) % (WORLD_W + 180)) - 90.0f;
        float baseY = static_cast<float>((i * 131 + 47) % (WORLD_H + 100));
        float y = std::fmod(baseY - rainOffset * speed, static_cast<float>(WORLD_H + 100));
        if (y < 0.0f) y += static_cast<float>(WORLD_H + 100);
        float length = 16.0f + layer * 8.0f;
        float width = 1.3f + layer * 0.65f;
        color(0.70f + layer * 0.08f, 0.88f + layer * 0.04f, 1.0f, 0.48f + layer * 0.16f);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + 11.0f + width, y + length);
        glVertex2f(x + 11.0f, y + length);
    }
    glEnd();

    // Animated splashes where raindrops hit the flood water.
    for (int i = 0; i < 48; ++i) {
        float x = static_cast<float>((i * 109 + 23) % WORLD_W);
        float phase = std::fmod(rainOffset * 0.018f + i * 0.37f, 1.0f);
        float radius = 2.0f + phase * 10.0f;
        float y = waterLevel + std::sin(x * 0.04f + wavePhase) * 3.0f;
        color(0.78f, 0.94f, 1.0f, (1.0f - phase) * 0.78f);
        line(x - radius, y, x + radius, y, 1.4f);
        line(x - radius * 0.45f, y + 2.0f, x, y + 5.0f + phase * 5.0f, 1.2f);
        line(x + radius * 0.45f, y + 2.0f, x, y + 5.0f + phase * 5.0f, 1.2f);
    }
}

void drawLightning() {
    if (lightningFlash <= 0.0f) return;
    color(0.86f, 0.93f, 1.0f, std::min(0.24f, lightningFlash * 0.32f));
    rectangle(0.0f, 0.0f, WORLD_W, WORLD_H);
    color(1.0f, 0.96f, 0.68f, std::min(1.0f, lightningFlash * 2.0f));
    glLineWidth(5.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(650.0f, 610.0f);
    glVertex2f(625.0f, 540.0f);
    glVertex2f(652.0f, 540.0f);
    glVertex2f(615.0f, 455.0f);
    glVertex2f(632.0f, 515.0f);
    glVertex2f(604.0f, 515.0f);
    glVertex2f(650.0f, 610.0f);
    glEnd();
}

void drawButton(float x1, float y1, float x2, float y2, const std::string& label, bool active = false) {
    color(active ? 0.93f : 0.14f, active ? 0.59f : 0.22f, active ? 0.18f : 0.28f, 0.93f);
    rectangle(x1, y1, x2, y2);
    color(1.0f, 1.0f, 1.0f);
    text(x1 + 13.0f, y1 + 15.0f, label, GLUT_BITMAP_HELVETICA_12);
}

void drawHUD() {
    color(0.04f, 0.09f, 0.12f, 0.86f);
    rectangle(0.0f, 646.0f, WORLD_W, WORLD_H);

    std::ostringstream rescued;
    rescued << "RESCUED: " << rescuedCount << "/" << survivors.size();
    std::ostringstream onboard;
    onboard << "ON BOAT: " << onboardCount << "/2";
    std::ostringstream scoreText;
    scoreText << "SCORE: " << score;
    std::ostringstream timeText;
    timeText << "TIME: " << static_cast<int>(std::max(0.0f, GAME_DURATION - elapsedSeconds)) << "s";
    std::ostringstream waterText;
    waterText << "WATER: " << static_cast<int>(waterLevel - 140.0f) << " cm";

    color(1.0f, 1.0f, 1.0f);
    text(20.0f, 668.0f, rescued.str(), GLUT_BITMAP_HELVETICA_18);
    text(190.0f, 668.0f, onboard.str(), GLUT_BITMAP_HELVETICA_18);
    text(360.0f, 668.0f, scoreText.str(), GLUT_BITMAP_HELVETICA_18);
    text(500.0f, 668.0f, timeText.str(), GLUT_BITMAP_HELVETICA_18);
    text(640.0f, 668.0f, waterText.str(), GLUT_BITMAP_HELVETICA_18);

    drawButton(850.0f, 655.0f, 930.0f, 689.0f, paused ? "RESUME" : "PAUSE", paused);
    drawButton(940.0f, 655.0f, 1027.0f, 689.0f, raining ? "RAIN ON" : "RAIN OFF", raining);
    drawButton(1037.0f, 655.0f, 1115.0f, 689.0f, "RESET");
    drawButton(1125.0f, 655.0f, 1185.0f, 689.0f, "HELP", showHelp);

    if (messageTimer > 0.0f) {
        color(0.03f, 0.08f, 0.10f, 0.82f);
        rectangle(360.0f, 18.0f, 840.0f, 58.0f);
        color(1.0f, 0.93f, 0.48f);
        centeredText(32.0f, statusMessage, GLUT_BITMAP_HELVETICA_18);
    }
}

void drawHelpPanel() {
    if (!showHelp) return;
    color(0.02f, 0.05f, 0.07f, 0.94f);
    rectangle(285.0f, 165.0f, 915.0f, 545.0f);
    color(0.95f, 0.66f, 0.18f);
    centeredText(500.0f, "HOW TO PLAY", GLUT_BITMAP_TIMES_ROMAN_24);
    color(1.0f, 1.0f, 1.0f);
    text(355.0f, 450.0f, "LEFT / RIGHT ARROW  -  Move the rescue boat");
    text(355.0f, 410.0f, "E  -  Pick up survivor / unload at shelter");
    text(355.0f, 370.0f, "P  -  Pause or resume");
    text(355.0f, 330.0f, "R  -  Toggle rain     N  -  Toggle day/night");
    text(355.0f, 290.0f, "+ / -  -  Change flood difficulty");
    text(355.0f, 250.0f, "H  -  Close help      ESC  -  Return to menu");
    color(0.77f, 0.90f, 0.96f);
    centeredText(198.0f, "Boat capacity: 2 people. Rescue everyone before time runs out.");
}

void drawMenu() {
    drawBackground();
    drawVillage();
    drawWater();
    drawShelter();
    drawBoat();
    drawRain();
    color(0.015f, 0.04f, 0.06f, 0.78f);
    rectangle(150.0f, 122.0f, 1050.0f, 590.0f);
    color(0.96f, 0.64f, 0.15f);
    centeredText(510.0f, "MONSOON FLOOD RESCUE", GLUT_BITMAP_TIMES_ROMAN_24);
    color(0.92f, 0.96f, 0.98f);
    centeredText(468.0f, "2D Interactive Evacuation Simulator", GLUT_BITMAP_HELVETICA_18);

    color(0.80f, 0.89f, 0.93f);
    centeredText(397.0f, "A Bangladesh-inspired OpenGL / GLUT graphics lab project");
    centeredText(355.0f, "Navigate the rescue boat, collect stranded villagers,");
    centeredText(323.0f, "and transport them safely before the flood becomes dangerous.");

    color(0.12f, 0.55f, 0.35f);
    rectangle(445.0f, 220.0f, 755.0f, 282.0f);
    color(1.0f, 1.0f, 1.0f);
    centeredText(242.0f, "PRESS ENTER OR S TO START", GLUT_BITMAP_HELVETICA_18);
    color(0.76f, 0.84f, 0.89f);
    centeredText(168.0f, "Controls: Arrow keys + E | H for help | ESC to quit");
}

void drawEndScreen(bool won) {
    drawBackground();
    drawVillage();
    drawWater();
    drawShelter();
    drawBoat();
    color(0.02f, 0.04f, 0.06f, 0.84f);
    rectangle(270.0f, 180.0f, 930.0f, 540.0f);
    color(won ? 0.25f : 0.90f, won ? 0.86f : 0.28f, won ? 0.48f : 0.20f);
    centeredText(455.0f, won ? "MISSION ACCOMPLISHED!" : "MISSION FAILED", GLUT_BITMAP_TIMES_ROMAN_24);

    std::ostringstream result;
    result << "Rescued: " << rescuedCount << "   Lost: " << lostCount << "   Score: " << score;
    color(1.0f, 1.0f, 1.0f);
    centeredText(385.0f, result.str(), GLUT_BITMAP_HELVETICA_18);
    color(0.78f, 0.87f, 0.91f);
    centeredText(330.0f, won ? "Every stranded villager reached the flood shelter safely."
                             : "The timer ended or rising water reached a survivor.");
    color(0.93f, 0.62f, 0.17f);
    centeredText(245.0f, "PRESS R TO RESTART OR ESC FOR MENU", GLUT_BITMAP_HELVETICA_18);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (gameState == GameState::MENU) {
        drawMenu();
    } else if (gameState == GameState::WON) {
        drawEndScreen(true);
    } else if (gameState == GameState::GAME_OVER) {
        drawEndScreen(false);
    } else {
        drawBackground();
        drawVillage();
        drawWater();
        drawShelter();
        drawSurvivors();
        drawBoat();
        drawRain();
        drawLightning();
        drawHUD();
        drawHelpPanel();
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    windowWidth = std::max(1, w);
    windowHeight = std::max(1, h);
    float targetAspect = static_cast<float>(WORLD_W) / static_cast<float>(WORLD_H);
    float actualAspect = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);

    if (actualAspect > targetAspect) {
        int viewWidth = static_cast<int>(windowHeight * targetAspect);
        glViewport((windowWidth - viewWidth) / 2, 0, viewWidth, windowHeight);
    } else {
        int viewHeight = static_cast<int>(windowWidth / targetAspect);
        glViewport(0, (windowHeight - viewHeight) / 2, windowWidth, viewHeight);
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WORLD_W, 0.0, WORLD_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void tryRescueOrUnload() {
    if (gameState != GameState::PLAYING || paused || showHelp) return;

    if (boatX > 985.0f && onboardCount > 0) {
        int delivered = 0;
        for (Survivor& survivor : survivors) {
            if (survivor.onboard) {
                survivor.onboard = false;
                survivor.rescued = true;
                ++delivered;
            }
        }
        onboardCount = 0;
        rescuedCount += delivered;
        score += delivered * 100 + 25;
        setMessage("Villagers delivered safely to the flood shelter!");
        if (rescuedCount == static_cast<int>(survivors.size())) {
            score += static_cast<int>(std::max(0.0f, GAME_DURATION - elapsedSeconds)) * 3;
            gameState = GameState::WON;
        }
        return;
    }

    if (onboardCount >= 2) {
        setMessage("Boat is full! Deliver passengers to the right-side shelter.");
        return;
    }

    Survivor* nearest = nullptr;
    float bestDistance = 9999.0f;
    for (Survivor& survivor : survivors) {
        if (survivor.rescued || survivor.onboard || survivor.lost) continue;
        float distance = std::fabs(boatX - survivor.x);
        if (distance < 74.0f && distance < bestDistance) {
            nearest = &survivor;
            bestDistance = distance;
        }
    }

    if (nearest) {
        nearest->onboard = true;
        ++onboardCount;
        score += 20;
        setMessage("Survivor picked up! Continue or go to the shelter.");
    } else if (boatX > 985.0f) {
        setMessage("No passengers onboard. Find a stranded villager.");
    } else {
        setMessage("Move closer to a survivor, then press E.");
    }
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) {
        if (gameState == GameState::MENU) {
            glutLeaveMainLoop();
            return;
        } else {
            gameState = GameState::MENU;
            showHelp = false;
        }
        requestRedisplay();
        return;
    }

    if (gameState == GameState::MENU) {
        if (key == '\r' || key == '\n' || key == 's' || key == 'S') startGame();
        requestRedisplay();
        return;
    }

    if (gameState == GameState::WON || gameState == GameState::GAME_OVER) {
        if (key == 'r' || key == 'R') startGame();
        requestRedisplay();
        return;
    }

    switch (key) {
        case 'e': case 'E': tryRescueOrUnload(); break;
        case 'p': case 'P': paused = !paused; setMessage(paused ? "Simulation paused" : "Simulation resumed"); break;
        case 'r': case 'R': raining = !raining; setMessage(raining ? "Heavy rain enabled" : "Rain temporarily stopped"); break;
        case 'n': case 'N': nightMode = !nightMode; setMessage(nightMode ? "Night rescue mode" : "Day rescue mode"); break;
        case 'h': case 'H': showHelp = !showHelp; break;
        case '+': case '=': difficulty = std::min(2.0f, difficulty + 0.25f); setMessage("Flood speed increased"); break;
        case '-': case '_': difficulty = std::max(0.5f, difficulty - 0.25f); setMessage("Flood speed decreased"); break;
        default: break;
    }
    requestRedisplay();
}

void specialKeys(int key, int, int) {
    if (gameState != GameState::PLAYING || paused || showHelp) return;
    if (key == GLUT_KEY_LEFT) {
        boatX -= 19.0f;
        boatTilt = 3.5f;
    } else if (key == GLUT_KEY_RIGHT) {
        boatX += 19.0f;
        boatTilt = -3.5f;
    } else if (key == GLUT_KEY_UP) {
        boatX += 8.0f;
        score += 1;
        boatTilt = -1.5f;
    } else if (key == GLUT_KEY_DOWN) {
        boatX -= 8.0f;
        boatTilt = 1.5f;
    }
    boatX = std::clamp(boatX, 72.0f, 1128.0f);
    requestRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    float worldX = static_cast<float>(x) * WORLD_W / static_cast<float>(windowWidth);
    float worldY = WORLD_H - static_cast<float>(y) * WORLD_H / static_cast<float>(windowHeight);

    if (gameState == GameState::MENU && worldX >= 445.0f && worldX <= 755.0f && worldY >= 220.0f && worldY <= 282.0f) {
        startGame();
    } else if (gameState == GameState::PLAYING && worldY >= 650.0f) {
        if (worldX >= 850.0f && worldX <= 930.0f) paused = !paused;
        else if (worldX >= 940.0f && worldX <= 1027.0f) raining = !raining;
        else if (worldX >= 1037.0f && worldX <= 1115.0f) startGame();
        else if (worldX >= 1125.0f) showHelp = !showHelp;
    }
    requestRedisplay();
}

void update(int) {
    if (glutGetWindow() == 0) return;

    constexpr float dt = 0.016f;
    wavePhase += dt * 2.6f;
    cloudOffset += dt * (raining ? 13.0f : 7.0f);
    rainOffset += dt * 940.0f;
    boatBob = std::sin(wavePhase * 1.3f) * 3.0f;
    boatTilt *= 0.90f;
    lightningFlash = std::max(0.0f, lightningFlash - dt * 2.8f);

    if (gameState == GameState::PLAYING && !paused && !showHelp) {
        elapsedSeconds += dt;
        if (messageTimer > 0.0f) messageTimer -= dt;

        float riseRate = raining ? 0.82f : 0.16f;
        waterLevel = std::min(284.0f, waterLevel + riseRate * difficulty * dt);

        if (raining) {
            lightningTimer -= dt;
            if (lightningTimer <= 0.0f) {
                lightningFlash = 0.65f;
                lightningTimer = 5.0f + static_cast<float>(std::rand() % 60) / 10.0f;
            }
        }

        for (Survivor& survivor : survivors) {
            if (!survivor.rescued && !survivor.onboard && !survivor.lost && waterLevel > survivor.roofY + 9.0f) {
                survivor.lost = true;
                ++lostCount;
                score = std::max(0, score - 50);
                setMessage("Rising water reached a survivor!");
            }
        }

        if (lostCount > 0 || elapsedSeconds >= GAME_DURATION) {
            gameState = GameState::GAME_OVER;
        }
    }

    requestRedisplay();
    if (glutGetWindow() != 0) {
        glutTimerFunc(16, update, 0);
    }
}

void initializeOpenGL() {
    glClearColor(0.08f, 0.13f, 0.16f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
}

}  // namespace

int main(int argc, char** argv) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WORLD_W, WORLD_H);
    glutInitWindowPosition(60, 40);
    glutCreateWindow("Monsoon Flood Rescue - GLUT Project");
    initializeOpenGL();
    resetGame();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutMainLoop();
    return 0;
}
