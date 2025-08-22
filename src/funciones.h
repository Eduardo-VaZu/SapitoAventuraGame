#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <fstream>
#include <thread>     // Para reproducir música en segundo plano
#include <string>


// Si GL_CLAMP_TO_EDGE no está definido, lo definimos manualmente
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// Constantes del juego
const int SPRITE_WIDTH = 19;
const int SPRITE_HEIGHT = 18;
const int TRONCO_WIDTH = 38;
const int TRONCO_HEIGHT = 18;
const float pixelSize = 0.5f;

// Constantes de la ventana
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Constantes del juego
const int INITIAL_LIVES = 3;
const float FROG_JUMP_DISTANCE = 5.0f;
const float PLATFORM_SPEED = 0.8f;
const int NUM_ROWS = 8;
const float ROW_HEIGHT = 5.0f;

// Estructura para representar una plataforma
struct Platform {
    float x, y;
    int type; // 0 = nenufar, 1 = tronco
    float speed;
    bool direction; // true = derecha, false = izquierda
};

// Estructura para representar un escarabajo (vida extra)
struct Beetle {
    float x, y;
    bool active;
    int platformIndex;
};

// Estructura para área de botón del menú
struct ButtonArea {
    float x1, y1, x2, y2; // coordenadas en OpenGL
};

// Variables globales del juego
extern float frogX, frogY;
extern int lives;
extern bool gameOver;
extern bool gameWon;
extern bool jumping;
extern float jumpTimer;
extern int frogDirection;
extern std::vector<Platform> platforms;
extern std::vector<Beetle> beetles;
extern float gameTime;
extern bool platformsPaused;
extern GLuint waterTexture;
extern GLuint grassTexture;

// Variables globales del menú
extern bool showMenu;
extern int selectedMenuItem; // 0=JUGAR, 1=AJUSTES, 2=CREDITOS
extern float menuTime;
extern GLuint menuTexture; // Textura OpenGL para la imagen
extern int menuImageWidth, menuImageHeight;
extern ButtonArea menuButtons[3];
extern bool inCreditsMenu;
extern GLuint creditsTexture;

// Variables globales de audio simple
extern bool musicEnabled;
extern std::string currentMusicType; // "menu" o "game"


// Nuevas variables globales para el menú de ajustes
extern bool inSettingsMenu;
extern GLuint settingsMusicOnTexture;
extern GLuint settingsMusicOffTexture;

// Funciones de dibujo de sprites
void drawFrog();
void drawFrogJump();
void drawNenufar();
void drawTronco();
void drawBeetle();
void drawFlag();
void drawVictoryScreen();

// Funciones del menú
void initMenu();
void drawMenu();
void drawMenuBackground();
void drawSelectionEffect();
void handleMenuInput(int key);
void handleMenuKeyboard(unsigned char key, int x, int y);
void updateMenu();
bool loadMenuImage(const char* filename);
void setupSettingsButtons();

// Funciones de audio simples
void playMenuMusic();
void playGameMusic();
void stopMusic();

// NUEVAS FUNCIONES DE AUDIO:
void playSoundEffect(const std::string& soundFile);
void playMenuMusicAlternative();
void playGameMusicAlternative();
void playMenuMusicSimple();

// Funciones del juego
void initGame();
void updateGame();
void drawGame();
void checkCollisions();
void resetFrog();
void generatePlatforms();
void updatePlatforms();
void drawPlatforms();
void drawUI();
void drawGameOver();
void drawWinScreen();
void loadGameTextures();
GLuint loadBMPTexture(const char* filename);
void drawTexturedWater();
void drawTexturedGrass();
bool loadSettingsImages();
void drawDefeatScreen();
bool loadCreditsImage();
void drawGameControls();
void drawArrowUp(float x, float y, float size);
void drawArrowDown(float x, float y, float size);
void drawArrowLeft(float x, float y, float size);
void drawArrowRight(float x, float y, float size);

// Funciones de entrada
void keyboard(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);

// Funciones de OpenGL
void display();
void timer(int value);
void reshape(int width, int height);

// Funciones auxiliares
bool isOnPlatform(float frogX, float frogY);
Platform* getFrogPlatform(float frogX, float frogY);
void collectBeetle(int beetleIndex);

#endif
