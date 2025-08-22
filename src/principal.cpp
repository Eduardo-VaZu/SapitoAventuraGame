// ARCHIVO: principal.cpp (ACTUALIZADO)
#include "funciones.h"

int main(int argc, char** argv) {
    // Inicializar GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Sapito Aventura");

    // Configurar OpenGL
    glClearColor(0.0f, 0.3f, 0.6f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-40.0, 40.0, -30.0, 30.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    // Habilitar blending para efectos de transparencia
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Inicializar el menú primero
    initMenu();

    // Registrar funciones de callback
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, timer, 0); // ~60 FPS

    // Iniciar el bucle principal
    glutMainLoop();

    return 0;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (showMenu) {
        drawMenu();
    } else {
        drawGame();
    }

    glutSwapBuffers();
}

void timer(int value) {
    if (showMenu) {
        updateMenu();
    } else {
        updateGame();
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-40.0, 40.0, -30.0, 30.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    if (showMenu) {
        handleMenuKeyboard(key, x, y);
    } else {
        switch (key) {
            case 'r':
            case 'R':
                if (gameOver || gameWon) {
                    initGame();
                    playGameMusic(); // Reiniciar música del juego desde el inicio
                }
                break;
            case 'p':
            case 'P':
                // Pausar/reanudar plataformas (solo durante el juego)
                if (!gameOver && !gameWon) {
                    platformsPaused = !platformsPaused;
                }
                break;
            case 'm':
            case 'M':
                // Volver al menú principal
                showMenu = true;
                initMenu(); // Esto ya incluye playMenuMusic()
                break;
            case 's':
            case 'S':
                // Activar/desactivar música
                musicEnabled = !musicEnabled;
                if (!musicEnabled) {
                    stopMusic();
                    std::cout << "Música desactivada" << std::endl;
                } else {
                    if (showMenu) {
                        playMenuMusic();
                    } else {
                        playGameMusic();
                    }
                    std::cout << "Música activada" << std::endl;
                }
                break;
            case 27: // ESC
                if (gameOver || gameWon) {
                    showMenu = true;
                    initMenu(); // Esto ya incluye playMenuMusic()
                } else {
                    // Durante el juego, ESC pausa o va al menú
                    showMenu = true;
                    initMenu(); // Esto ya incluye playMenuMusic()
                }
                break;
        }
    }
}

void specialKeys(int key, int x, int y) {
    if (showMenu) {
        handleMenuInput(key);
    } else {
        if (gameOver || gameWon) return;
        if (jumping) return; // No permitir movimiento durante el salto

        switch (key) {
            case GLUT_KEY_UP:
                if (frogY < 25.0f) {
                    frogY += FROG_JUMP_DISTANCE;
                    frogDirection = 0;
                    jumping = true;
                    jumpTimer = 0.0f;
                }
                break;
            case GLUT_KEY_DOWN:
                if (frogY > -25.0f) {
                    frogY -= FROG_JUMP_DISTANCE;
                    frogDirection = 1;
                    jumping = true;
                    jumpTimer = 0.0f;
                }
                break;
            case GLUT_KEY_LEFT:
                if (frogX > -35.0f) {
                    frogX -= FROG_JUMP_DISTANCE;
                    frogDirection = 2;
                    jumping = true;
                    jumpTimer = 0.0f;
                }
                break;
            case GLUT_KEY_RIGHT:
                if (frogX < 35.0f) {
                    frogX += FROG_JUMP_DISTANCE;
                    frogDirection = 3;
                    jumping = true;
                    jumpTimer = 0.0f;
                }
                break;
        }
    }
}

void drawGame() {
    // Dibujar fondo del río con textura
    drawTexturedWater();

    // Dibujar orillas con textura de pasto
    drawTexturedGrass();

    // Dibujar línea de meta con una sola bandera
    glColor3f(1.0f, 1.0f, 0.0f); // Fondo amarillo
    glBegin(GL_QUADS);
    glVertex2f(-40.0f, 24.0f);
    glVertex2f(40.0f, 24.0f);
    glVertex2f(40.0f, 27.0f);
    glVertex2f(-40.0f, 27.0f);
    glEnd();

    // Dibujar una sola bandera en el centro
    glPushMatrix();
    glTranslatef(0.0f, 25.5f, 0.0f);  // Centro del río
    glScalef(0.8f, 0.8f, 1.0f);       // Bandera un poco más grande
    drawFlag();
    glPopMatrix();

    // Texto de META (opcional, puedes comentarlo si no lo quieres)
    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(-8.0f, 25.5f);
    const char* metaText = "META";
    for (int i = 0; metaText[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, metaText[i]);
    }

    // Dibujar plataformas
    drawPlatforms();

    // Dibujar escarabajos
    for (const Beetle& beetle : beetles) {
        if (beetle.active) {
            glPushMatrix();
            glTranslatef(beetle.x, beetle.y, 0.0f);
            glScalef(0.3f, 0.3f, 1.0f);
            drawBeetle();
            glPopMatrix();
        }
    }

    // Dibujar sapo
    glPushMatrix();
    glTranslatef(frogX, frogY, 0.0f);

    // Rotar según la dirección
    switch (frogDirection) {
        case 1: glRotatef(180.0f, 0.0f, 0.0f, 1.0f); break; // Abajo
        case 2: glRotatef(90.0f, 0.0f, 0.0f, 1.0f); break;  // Izquierda
        case 3: glRotatef(-90.0f, 0.0f, 0.0f, 1.0f); break; // Derecha
    }

    glScalef(0.6f, 0.6f, 1.0f);  // Sapo más pequeño

    if (jumping) {
        drawFrogJump();
    } else {
        drawFrog();
    }
    glPopMatrix();

    // Dibujar UI
    drawUI();

    drawGameControls();

    // Dibujar pantallas de fin de juego
    if (gameOver) {
        drawGameOver();
    } else if (gameWon) {
        drawWinScreen();
    }
}
void drawPlatforms() {
    for (const Platform& platform : platforms) {
        glPushMatrix();
        glTranslatef(platform.x, platform.y, 0.0f);

        if (platform.type == 0) {
            glScalef(0.8f, 0.8f, 1.0f);  // Nenúfares tamaño original
            drawNenufar();
        } else {
            glScalef(0.5f, 0.5f, 1.0f);  // Troncos tamaño original
            drawTronco();
        }

        glPopMatrix();
    }
}

void drawUI() {
    // Dibujar vidas
    for (int i = 0; i < lives; i++) {
        glPushMatrix();
        glTranslatef(-35.0f + (i * 4.0f), 25.0f, 0.0f);
        glScalef(0.3f, 0.3f, 1.0f);
        drawBeetle();
        glPopMatrix();
    }

    // Dibujar texto de vidas
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-38.0f, 22.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'V');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'I');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'D');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'A');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'S');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, ':');

    // Instrucción para volver al menú
    glColor3f(0.8f, 0.8f, 0.8f);
    glRasterPos2f(20.0f, 25.0f);
    const char* menuText = "M-Menu";
    for (int i = 0; menuText[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, menuText[i]);
    }
}

void drawGameOver() {
    // Fondo semi-transparente oscuro
    glColor4f(0.0f, 0.0f, 0.0f, 0.8f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glVertex2f(-40.0f, -30.0f);
    glVertex2f(40.0f, -30.0f);
    glVertex2f(40.0f, 30.0f);
    glVertex2f(-40.0f, 30.0f);
    glEnd();
    glDisable(GL_BLEND);

    // Dibujar la pantalla de derrota pixel art
    drawDefeatScreen();

    // Instrucciones en la parte inferior
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-18.0f, -25.0f);
    const char* restartText = "R-Jugar de nuevo  ESC-Menu";
    for (int i = 0; restartText[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, restartText[i]);
    }
}

void drawWinScreen() {
    // Fondo semi-transparente oscuro
    glColor4f(0.0f, 0.0f, 0.0f, 0.8f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glVertex2f(-40.0f, -30.0f);
    glVertex2f(40.0f, -30.0f);
    glVertex2f(40.0f, 30.0f);
    glVertex2f(-40.0f, 30.0f);
    glEnd();
    glDisable(GL_BLEND);

    // Dibujar la pantalla de victoria pixel art
    drawVictoryScreen();

    // Instrucciones en la parte inferior
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-18.0f, -25.0f);
    const char* restartText = "R-Jugar de nuevo  ESC-Menu";
    for (int i = 0; restartText[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, restartText[i]);
    }
}
