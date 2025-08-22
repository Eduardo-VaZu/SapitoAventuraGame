#include "funciones.h"

// Definir e incluir stb_image
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Variables globales del juego
float frogX = 0.0f, frogY = -25.0f;
int lives = INITIAL_LIVES;
bool gameOver = false;
bool gameWon = false;
bool jumping = false;
float jumpTimer = 0.0f;
int frogDirection = 0;
std::vector<Platform> platforms;
std::vector<Beetle> beetles;
float gameTime = 0.0f;
bool platformsPaused = false;
GLuint waterTexture = 0;
GLuint grassTexture = 0;

// Variables globales de audio simple
bool musicEnabled = true;
std::string currentMusicType = "";
bool inSettingsMenu = false;
GLuint settingsMusicOnTexture = 0;
GLuint settingsMusicOffTexture = 0;

// Variables globales del menú
bool showMenu = true;
int selectedMenuItem = 0;
float menuTime = 0.0f;
GLuint menuTexture = 0;
int menuImageWidth = 0, menuImageHeight = 0;
ButtonArea menuButtons[3];
bool inCreditsMenu = false;
GLuint creditsTexture = 0;

bool loadMenuImage(const char* filename) {
    int width, height, channels;

    // Cargar la imagen PNG
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);

    if (!data) {
        std::cout << "Error: No se pudo cargar la imagen: " << filename << std::endl;
        std::cout << "Razón: " << stbi_failure_reason() << std::endl;
        return false;
    }

    menuImageWidth = width;
    menuImageHeight = height;

    // Generar textura OpenGL
    glGenTextures(1, &menuTexture);
    glBindTexture(GL_TEXTURE_2D, menuTexture);

    // Configurar parámetros de textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Cargar datos de imagen a OpenGL
    if (channels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else if (channels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }

    // Liberar memoria
    stbi_image_free(data);

    std::cout << "Imagen cargada exitosamente: " << width << "x" << height << " con " << channels << " canales" << std::endl;
    return true;
}

void initMenu() {
    showMenu = true;
    selectedMenuItem = 0;
    menuTime = 0.0f;
    inSettingsMenu = false; // Siempre empezar en menú principal
    inCreditsMenu = false;  // AGREGAR ESTA LÍNEA

    // Cargar imagen de fondo del menú principal
    if (!loadMenuImage("assets/img/fondo de inicio 800x600.png")) {
        std::cout << "Advertencia: Usando fondo simulado" << std::endl;
    }

    // Cargar imágenes de ajustes
    loadSettingsImages();

    // Cargar imagen de créditos - AGREGAR ESTA LÍNEA
    loadCreditsImage();

    // Reproducir música del menú
    playMenuMusic();

    // Definir áreas de los botones para menú principal
    menuButtons[0].x1 = (451.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[0].x2 = (706.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[0].y1 = 30.0f - (325.0f / 600.0f) * 60.0f;
    menuButtons[0].y2 = 30.0f - (250.0f / 600.0f) * 60.0f;

    menuButtons[1].x1 = (451.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[1].x2 = (706.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[1].y1 = 30.0f - (421.0f / 600.0f) * 60.0f;
    menuButtons[1].y2 = 30.0f - (352.0f / 600.0f) * 60.0f;

    menuButtons[2].x1 = (451.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[2].x2 = (706.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[2].y1 = 30.0f - (520.0f / 600.0f) * 60.0f;
    menuButtons[2].y2 = 30.0f - (446.0f / 600.0f) * 60.0f;
}

void updateMenu() {
    if (showMenu) {
        menuTime += 0.016f; // ~60 FPS
    }
}

void handleMenuInput(int key) {
    if (inSettingsMenu) {
        // En el menú de ajustes, solo permitir seleccionar el botón de música
        // No hacer nada con las flechas, ya que solo hay un botón
        return;
    } else if (inCreditsMenu) {
        // En el menú de créditos, no permitir navegación con flechas
        // Solo ESC para salir
        return;
    } else {
        // Navegación normal en menú principal
        switch(key) {
            case GLUT_KEY_UP:
                selectedMenuItem = (selectedMenuItem - 1 + 3) % 3;
                break;
            case GLUT_KEY_DOWN:
                selectedMenuItem = (selectedMenuItem + 1) % 3;
                break;
        }
    }
}

void handleMenuKeyboard(unsigned char key, int x, int y) {
    if (key == ' ' || key == 13) { // Espacio o Enter
        if (inSettingsMenu) {
            // Estamos en el menú de ajustes
            if (selectedMenuItem == 1) { // Botón de música
                // Alternar música
                musicEnabled = !musicEnabled;
                if (musicEnabled) {
                    playMenuMusic();
                    std::cout << "Música activada" << std::endl;
                } else {
                    stopMusic();
                    std::cout << "Música desactivada" << std::endl;
                }
            }
        } else if (inCreditsMenu) {
            // En créditos no hacer nada con Enter/Espacio
            return;
        } else {
            // Estamos en el menú principal
            switch(selectedMenuItem) {
                case 0: // JUGAR
                    showMenu = false;
                    initGame();
                    playGameMusic();
                    break;
                case 1: // AJUSTES
                    inSettingsMenu = true;
                    selectedMenuItem = 1; // Seleccionar el botón de música por defecto
                    setupSettingsButtons(); // Reconfigurar botones
                    std::cout << "Entrando a ajustes" << std::endl;
                    break;
                case 2: // CRÉDITOS
                    inCreditsMenu = true;
                    std::cout << "Mostrando créditos" << std::endl;
                    break;
            }
        }
    }
    else if (key == 27) { // ESC
        if (inSettingsMenu) {
            // Volver al menú principal desde ajustes
            inSettingsMenu = false;
            selectedMenuItem = 1; // Volver a seleccionar "Ajustes"
            initMenu(); // Recargar menú principal
            std::cout << "Volviendo al menú principal" << std::endl;
        } else if (inCreditsMenu) {
            // Volver al menú principal desde créditos
            inCreditsMenu = false;
            selectedMenuItem = 2; // Volver a seleccionar "Créditos"
            // No necesitamos recargar todo el menú, solo cambiar el estado
            std::cout << "Volviendo al menú principal desde créditos" << std::endl;
        } else {
            // Salir del juego
            stopMusic();
            exit(0);
        }
    }
}

void drawMenuBackground() {
    GLuint currentTexture = 0;

    if (inSettingsMenu) {
        // Elegir la textura según el estado de la música
        currentTexture = musicEnabled ? settingsMusicOnTexture : settingsMusicOffTexture;
    } else if (inCreditsMenu) {
        // Usar la textura de créditos
        currentTexture = creditsTexture;
    } else {
        // Usar la textura del menú principal
        currentTexture = menuTexture;
    }

    if (currentTexture != 0) {
        // Dibujar imagen de fondo usando textura
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, currentTexture);

        glColor3f(1.0f, 1.0f, 1.0f); // Color blanco para no alterar la imagen

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-40.0f, -30.0f); // Esquina inferior izquierda
        glTexCoord2f(1.0f, 1.0f); glVertex2f(40.0f, -30.0f);  // Esquina inferior derecha
        glTexCoord2f(1.0f, 0.0f); glVertex2f(40.0f, 30.0f);   // Esquina superior derecha
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-40.0f, 30.0f);  // Esquina superior izquierda
        glEnd();

        glDisable(GL_TEXTURE_2D);
    } else {
        // Fondo de respaldo si no se pudo cargar la imagen
        glColor3f(0.5f, 0.8f, 1.0f);
        glBegin(GL_QUADS);
        glVertex2f(-40.0f, 10.0f);
        glVertex2f(40.0f, 10.0f);
        glVertex2f(40.0f, 30.0f);
        glVertex2f(-40.0f, 30.0f);
        glEnd();

        // Agua
        glColor3f(0.2f, 0.6f, 0.9f);
        glBegin(GL_QUADS);
        glVertex2f(-40.0f, -15.0f);
        glVertex2f(40.0f, -15.0f);
        glVertex2f(40.0f, 10.0f);
        glVertex2f(-40.0f, 10.0f);
        glEnd();

        // Pasto
        glColor3f(0.3f, 0.8f, 0.3f);
        glBegin(GL_QUADS);
        glVertex2f(-40.0f, -30.0f);
        glVertex2f(40.0f, -30.0f);
        glVertex2f(40.0f, -15.0f);
        glVertex2f(-40.0f, -15.0f);
        glEnd();

        // Banner amarillo
        glColor3f(1.0f, 0.9f, 0.3f);
        glBegin(GL_QUADS);
        glVertex2f(-35.0f, 15.0f);
        glVertex2f(25.0f, 15.0f);
        glVertex2f(25.0f, 25.0f);
        glVertex2f(-35.0f, 25.0f);
        glEnd();

        // Texto del título
        glColor3f(0.2f, 0.1f, 0.0f);
        glRasterPos2f(-30.0f, 19.0f);
        const char* title = "Sapito Aventura";
        for (int i = 0; title[i]; i++) {
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, title[i]);
        }

        // Botones azules
        for (int i = 0; i < 3; i++) {
            glColor3f(0.2f, 0.5f, 0.9f);
            glBegin(GL_QUADS);
            glVertex2f(menuButtons[i].x1, menuButtons[i].y1);
            glVertex2f(menuButtons[i].x2, menuButtons[i].y1);
            glVertex2f(menuButtons[i].x2, menuButtons[i].y2);
            glVertex2f(menuButtons[i].x1, menuButtons[i].y2);
            glEnd();

            // Borde de los botones
            glColor3f(0.1f, 0.3f, 0.7f);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(menuButtons[i].x1, menuButtons[i].y1);
            glVertex2f(menuButtons[i].x2, menuButtons[i].y1);
            glVertex2f(menuButtons[i].x2, menuButtons[i].y2);
            glVertex2f(menuButtons[i].x1, menuButtons[i].y2);
            glEnd();
        }

        // Textos de los botones
        const char* buttonTexts[] = {"JUGAR", "AJUSTES", "CREDITOS"};
        glColor3f(1.0f, 1.0f, 1.0f);

        for (int i = 0; i < 3; i++) {
            float textX = menuButtons[i].x1 + 8.0f;
            float textY = (menuButtons[i].y1 + menuButtons[i].y2) / 2.0f - 2.0f;
            glRasterPos2f(textX, textY);

            for (int j = 0; buttonTexts[i][j]; j++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, buttonTexts[i][j]);
            }
        }

        // Dibujar sapo usando sprite existente
        glPushMatrix();
        glTranslatef(-15.0f, 0.0f, 0.0f);
        glScalef(1.2f, 1.2f, 1.0f);
        drawFrog();
        glPopMatrix();

        // Dibujar troncos decorativos
        glPushMatrix();
        glTranslatef(-25.0f, 2.0f, 0.0f);
        glScalef(0.6f, 0.6f, 1.0f);
        drawTronco();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-25.0f, -8.0f, 0.0f);
        glScalef(0.6f, 0.6f, 1.0f);
        drawTronco();
        glPopMatrix();

        // Nenúfar decorativo
        glPushMatrix();
        glTranslatef(-5.0f, -5.0f, 0.0f);
        glScalef(0.8f, 0.8f, 1.0f);
        drawNenufar();
        glPopMatrix();
    }
}

void drawSelectionEffect() {
    if (inCreditsMenu) {
        // En créditos no mostrar ningún efecto de selección
        return;
    } else if (inSettingsMenu) {
        // En ajustes, solo mostrar efecto en el botón de música (índice 1)
        if (selectedMenuItem == 1) {
            float pulse = 0.4f + 0.4f * sin(menuTime * 4.0f);

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glColor4f(1.0f, 1.0f, 0.0f, pulse);
            glBegin(GL_QUADS);
            glVertex2f(menuButtons[1].x1 - 1.0f, menuButtons[1].y1 - 1.0f);
            glVertex2f(menuButtons[1].x2 + 1.0f, menuButtons[1].y1 - 1.0f);
            glVertex2f(menuButtons[1].x2 + 1.0f, menuButtons[1].y2 + 1.0f);
            glVertex2f(menuButtons[1].x1 - 1.0f, menuButtons[1].y2 + 1.0f);
            glEnd();

            glDisable(GL_BLEND);

            glColor3f(1.0f, 1.0f, 0.0f);
            glLineWidth(4.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(menuButtons[1].x1 - 2.0f, menuButtons[1].y1 - 2.0f);
            glVertex2f(menuButtons[1].x2 + 2.0f, menuButtons[1].y1 - 2.0f);
            glVertex2f(menuButtons[1].x2 + 2.0f, menuButtons[1].y2 + 2.0f);
            glVertex2f(menuButtons[1].x1 - 2.0f, menuButtons[1].y2 + 2.0f);
            glEnd();
        }
    } else {
        // Efecto de selección normal para menú principal
        if (selectedMenuItem >= 0 && selectedMenuItem < 3) {
            float pulse = 0.4f + 0.4f * sin(menuTime * 4.0f);

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glColor4f(1.0f, 1.0f, 0.0f, pulse);
            glBegin(GL_QUADS);
            glVertex2f(menuButtons[selectedMenuItem].x1 - 1.0f, menuButtons[selectedMenuItem].y1 - 1.0f);
            glVertex2f(menuButtons[selectedMenuItem].x2 + 1.0f, menuButtons[selectedMenuItem].y1 - 1.0f);
            glVertex2f(menuButtons[selectedMenuItem].x2 + 1.0f, menuButtons[selectedMenuItem].y2 + 1.0f);
            glVertex2f(menuButtons[selectedMenuItem].x1 - 1.0f, menuButtons[selectedMenuItem].y2 + 1.0f);
            glEnd();

            glDisable(GL_BLEND);

            glColor3f(1.0f, 1.0f, 0.0f);
            glLineWidth(4.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(menuButtons[selectedMenuItem].x1 - 2.0f, menuButtons[selectedMenuItem].y1 - 2.0f);
            glVertex2f(menuButtons[selectedMenuItem].x2 + 2.0f, menuButtons[selectedMenuItem].y1 - 2.0f);
            glVertex2f(menuButtons[selectedMenuItem].x2 + 2.0f, menuButtons[selectedMenuItem].y2 + 2.0f);
            glVertex2f(menuButtons[selectedMenuItem].x1 - 2.0f, menuButtons[selectedMenuItem].y2 + 2.0f);
            glEnd();
        }
    }
}

void drawMenu() {
    // 1. Dibujar fondo (usando tu imagen real)
    drawMenuBackground();

    // 2. Dibujar efecto de selección
    drawSelectionEffect();
}

// Todas las funciones del juego permanecen exactamente iguales
void initGame() {
    frogX = 0.0f;
    frogY = -25.0f;
    lives = INITIAL_LIVES;
    gameOver = false;
    gameWon = false;
    jumping = false;
    jumpTimer = 0.0f;
    frogDirection = 0;
    gameTime = 0.0f;
    platformsPaused = false;

    platforms.clear();
    beetles.clear();

    // Cargar texturas del juego
    loadGameTextures();

    generatePlatforms();
    srand(time(nullptr));
}

void generatePlatforms() {
    platforms.clear();
    beetles.clear();

    for (int row = 0; row < NUM_ROWS; row++) {
        float rowY = -20.0f + (row * ROW_HEIGHT);
        bool direction = (row % 2 == 0);
        float speed = 0.3f + (row * 0.01f);
        int numPlatforms = 3 + (row % 2);

        for (int i = 0; i < numPlatforms; i++) {
            Platform platform;
            platform.y = rowY;
            platform.direction = direction;
            platform.speed = speed;
            platform.type = (row % 3 == 0) ? 0 : 1;

            if (direction) {
                platform.x = -40.0f + (i * 20.0f);
            } else {
                platform.x = 40.0f - (i * 20.0f);
            }

            platforms.push_back(platform);

            if (rand() % 5 == 0) {
                Beetle beetle;
                beetle.x = platform.x;
                beetle.y = platform.y;
                beetle.active = true;
                beetle.platformIndex = platforms.size() - 1;
                beetles.push_back(beetle);
            }
        }
    }
}

void updateGame() {
    if (gameOver || gameWon) return;

    gameTime += 0.016f;

    if (jumping) {
        jumpTimer += 0.016f;
        if (jumpTimer >= 0.3f) {
            jumping = false;
            jumpTimer = 0.0f;
        }
    }

    updatePlatforms();
    checkCollisions();

    if (frogY >= 25.0f) {
        gameWon = true;
    }
}

void resetFrog() {
    frogX = 0.0f;
    frogY = -25.0f;
    frogDirection = 0;
    jumping = false;
    jumpTimer = 0.0f;
    lives--;

    if (lives <= 0) {
        gameOver = true;
    }
}

void updatePlatforms() {
    if (platformsPaused) return;

    // Corregir warning: usar size_t en lugar de int
    for (size_t i = 0; i < platforms.size(); i++) {
        Platform& platform = platforms[i];

        if (platform.direction) {
            platform.x += platform.speed;
            if (platform.x > 45.0f) {
                platform.x = -45.0f;
            }
        } else {
            platform.x -= platform.speed;
            if (platform.x < -45.0f) {
                platform.x = 45.0f;
            }
        }

        // Corregir warning: usar size_t en lugar de int
        for (size_t j = 0; j < beetles.size(); j++) {
            if (beetles[j].platformIndex == (int)i && beetles[j].active) {
                beetles[j].x = platform.x;
                beetles[j].y = platform.y;
            }
        }
    }
}

bool isOnPlatform(float frogX, float frogY) {
    for (const Platform& platform : platforms) {
        float platformLeft, platformRight, platformBottom, platformTop;

        if (platform.type == 0) {
            platformLeft = platform.x - 7.5f;
            platformRight = platform.x + 7.5f;
            platformBottom = platform.y - 3.5f;
            platformTop = platform.y + 3.5f;
        } else {
            platformLeft = platform.x - 9.5f;
            platformRight = platform.x + 9.5f;
            platformBottom = platform.y - 2.0f;
            platformTop = platform.y + 2.0f;
        }

        if (frogX >= platformLeft && frogX <= platformRight &&
            frogY >= platformBottom && frogY <= platformTop) {
            return true;
        }
    }
    return false;
}

Platform* getFrogPlatform(float frogX, float frogY) {
    for (Platform& platform : platforms) {
        float platformLeft, platformRight, platformBottom, platformTop;

        if (platform.type == 0) {
            platformLeft = platform.x - 7.5f;
            platformRight = platform.x + 7.5f;
            platformBottom = platform.y - 3.5f;
            platformTop = platform.y + 3.5f;
        } else {
            platformLeft = platform.x - 9.5f;
            platformRight = platform.x + 9.5f;
            platformBottom = platform.y - 2.0f;
            platformTop = platform.y + 2.0f;
        }

        if (frogX >= platformLeft && frogX <= platformRight &&
            frogY >= platformBottom && frogY <= platformTop) {
            return &platform;
        }
    }
    return nullptr;
}

void checkCollisions() {
    if (frogY > -23.0f && frogY < 18.0f) {
        if (!isOnPlatform(frogX, frogY)) {
            resetFrog();
            return;
        }

        Platform* platform = getFrogPlatform(frogX, frogY);
        if (platform) {
            if (platform->direction) {
                frogX += platform->speed;
            } else {
                frogX -= platform->speed;
            }

            if (frogX < -35.0f || frogX > 35.0f) {
                resetFrog();
                return;
            }
        }
    }

    // Corregir warning: usar size_t en lugar de int
    for (size_t i = 0; i < beetles.size(); i++) {
        if (beetles[i].active) {
            float dx = frogX - beetles[i].x;
            float dy = frogY - beetles[i].y;
            float distance = sqrt(dx*dx + dy*dy);

            if (distance < 3.0f) {
                collectBeetle((int)i);  // Cast a int para la función
            }
        }
    }
}

void collectBeetle(int beetleIndex) {
    beetles[beetleIndex].active = false;
    lives++;
    if (lives > 5) lives = 5;
}



void playMenuMusic() {
    if (!musicEnabled) return;

    if (currentMusicType != "menu") {
        stopMusic(); // Detener música actual
        currentMusicType = "menu";

        std::thread([]() {
            // Usar VLC en modo invisible (funciona mejor que PowerShell)
            system("vlc \"assets/audio/menu.wav\" --intf dummy --loop --quiet --no-video > nul 2>&1");
        }).detach();

        std::cout << "Reproduciendo música del menú" << std::endl;
    }
}

void playGameMusic() {
    if (!musicEnabled) return;

    if (currentMusicType != "game") {
        stopMusic(); // Detener música actual
        currentMusicType = "game";

        std::thread([]() {
            // Usar VLC en modo invisible
            system("vlc \"assets/audio/game.wav\" --intf dummy --loop --quiet --no-video > nul 2>&1");
        }).detach();

        std::cout << "Reproduciendo música del juego" << std::endl;
    }
}

void stopMusic() {
    if (currentMusicType.empty()) return;

    // Detener VLC
    system("taskkill /f /im vlc.exe > nul 2>&1");

    currentMusicType = "";
    std::cout << "Música detenida" << std::endl;
}

// FUNCIÓN PARA EFECTOS DE SONIDO (usando start pero cerrando rápido)
void playSoundEffect(const char* soundFile) {
    if (!musicEnabled) return;

    std::thread([soundFile]() {
        // Reproducir con VLC una sola vez (sin loop)
        std::string command = "vlc \"" + std::string(soundFile) + "\" --intf dummy --play-and-exit --quiet > nul 2>&1";
        system(command.c_str());
    }).detach();
}

// MÉTODO ALTERNATIVO SI VLC NO ESTÁ DISPONIBLE
void playMenuMusicAlternative() {
    if (!musicEnabled) return;

    if (currentMusicType != "menu") {
        stopMusic();
        currentMusicType = "menu";

        std::thread([]() {
            // Usar Windows Media Player con repetición
            system("start /min wmplayer \"assets/audio/menu.wav\" /repeat");
        }).detach();

        std::cout << "Reproduciendo música del menú (WMP)" << std::endl;
    }
}

void playGameMusicAlternative() {
    if (!musicEnabled) return;

    if (currentMusicType != "game") {
        stopMusic();
        currentMusicType = "game";

        std::thread([]() {
            // Usar Windows Media Player con repetición
            system("start /min wmplayer \"assets/audio/game.wav\" /repeat");
        }).detach();

        std::cout << "Reproduciendo música del juego (WMP)" << std::endl;
    }
}

// MÉTODO MÁS SIMPLE: Solo reproducir una vez
void playMenuMusicSimple() {
    if (!musicEnabled) return;

    if (currentMusicType != "menu") {
        currentMusicType = "menu";

        std::thread([]() {
            // Reproducir usando el reproductor predeterminado
            system("start \"\" \"assets/audio/menu.wav\"");
        }).detach();

        std::cout << "Reproduciendo música del menú (simple)" << std::endl;
    }
}

GLuint loadBMPTexture(const char* filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo abrir " << filename << std::endl;
        return 0;
    }

    // Leer header BMP
    char header[54];
    file.read(header, 54);

    // Verificar que es un BMP
    if (header[0] != 'B' || header[1] != 'M') {
        std::cout << "Error: " << filename << " no es un archivo BMP válido" << std::endl;
        file.close();
        return 0;
    }

    // Obtener información de la imagen
    int dataOffset = *(int*)&header[10];
    int width = *(int*)&header[18];
    int height = *(int*)&header[22];
    int bitsPerPixel = *(short*)&header[28];

    if (bitsPerPixel != 24) {
        std::cout << "Error: " << filename << " debe ser de 24 bits" << std::endl;
        file.close();
        return 0;
    }

    // Calcular tamaño de datos
    int bytesPerRow = ((width * 3 + 3) / 4) * 4;
    int imageSize = bytesPerRow * height;

    // Leer datos de la imagen
    std::vector<unsigned char> data(imageSize);
    file.seekg(dataOffset);
    file.read(reinterpret_cast<char*>(data.data()), imageSize);
    file.close();

    // Convertir BGR a RGB y voltear verticalmente
    std::vector<unsigned char> rgbData(width * height * 3);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int srcIndex = y * bytesPerRow + x * 3;
            int dstIndex = ((height - 1 - y) * width + x) * 3;

            rgbData[dstIndex] = data[srcIndex + 2];     // R
            rgbData[dstIndex + 1] = data[srcIndex + 1]; // G
            rgbData[dstIndex + 2] = data[srcIndex];     // B
        }
    }

    // Crear textura OpenGL
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, rgbData.data());

    std::cout << "Textura cargada: " << filename << " (" << width << "x" << height << ")" << std::endl;
    return textureID;
}

void loadGameTextures() {
    std::cout << "Cargando texturas del juego..." << std::endl;

    // Cargar textura de agua
    waterTexture = loadBMPTexture("assets/textures/water.bmp");
    if (waterTexture == 0) {
        std::cout << "Advertencia: No se pudo cargar la textura de agua" << std::endl;
    }

    // Cargar textura de pasto
    grassTexture = loadBMPTexture("assets/textures/grass.bmp");
    if (grassTexture == 0) {
        std::cout << "Advertencia: No se pudo cargar la textura de pasto" << std::endl;
    }

    std::cout << "Texturas cargadas correctamente" << std::endl;
}

bool loadSettingsImages() {
    // Cargar imagen con música activada
    int width, height, channels;
    unsigned char* data = stbi_load("assets/img/fondo de musica check 800x600.png", &width, &height, &channels, 0);

    if (!data) {
        std::cout << "Error: No se pudo cargar fondo de musica check" << std::endl;
        return false;
    }

    glGenTextures(1, &settingsMusicOnTexture);
    glBindTexture(GL_TEXTURE_2D, settingsMusicOnTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (channels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else if (channels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    stbi_image_free(data);

    // Cargar imagen con música desactivada
    data = stbi_load("assets/img/fondo de musica no check 800x600.png", &width, &height, &channels, 0);

    if (!data) {
        std::cout << "Error: No se pudo cargar fondo de musica no check" << std::endl;
        return false;
    }

    glGenTextures(1, &settingsMusicOffTexture);
    glBindTexture(GL_TEXTURE_2D, settingsMusicOffTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (channels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else if (channels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    stbi_image_free(data);

    std::cout << "Imágenes de ajustes cargadas correctamente" << std::endl;
    return true;
}

void setupSettingsButtons() {
    // Solo redefinir el botón de ajustes (índice 1) con las nuevas coordenadas
    menuButtons[1].x1 = (451.0f / 800.0f) * 80.0f - 40.0f;
    menuButtons[1].x2 = (784.0f / 800.0f) * 80.0f - 40.0f; // Nueva coordenada X
    menuButtons[1].y1 = 30.0f - (421.0f / 600.0f) * 60.0f; // Y se queda igual
    menuButtons[1].y2 = 30.0f - (352.0f / 600.0f) * 60.0f; // Y se queda igual
}


bool loadCreditsImage() {
    int width, height, channels;
    unsigned char* data = stbi_load("assets/img/pantalla creditos 800x600.png", &width, &height, &channels, 0);

    if (!data) {
        std::cout << "Error: No se pudo cargar pantalla creditos" << std::endl;
        return false;
    }

    glGenTextures(1, &creditsTexture);
    glBindTexture(GL_TEXTURE_2D, creditsTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (channels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else if (channels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    stbi_image_free(data);

    std::cout << "Imagen de créditos cargada correctamente" << std::endl;
    return true;
}
