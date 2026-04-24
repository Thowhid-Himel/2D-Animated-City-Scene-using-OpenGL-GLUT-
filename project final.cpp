#include <GL/glut.h>
#include <cmath>

// ================= STATES =================
bool isNight = false;
bool lampOn = false;
bool showBirds = true;
bool showClouds = true;
bool isRaining = false;

float carX = -1.2f;
float carX2 = -1.8f;
float pedX = 1.2f;
float cloudX = -1.5f;
float birdX = -1.5f;

float rainY[100];
float rainX[100];

float walkCycle = 0.0f;
float lampSwing = 0.0f;

// ================= UTILS =================
void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (float a = 0; a <= 6.28; a += 0.1f)
        glVertex2f(cx + cos(a) * r, cy + sin(a) * r);
    glEnd();
}

// ================= NEW COMPONENTS =================
void drawBangladeshFlag(float x, float y) {
    // Flag Pole
    glColor3f(0.3f, 0.3f, 0.3f);
    drawRect(x, y, 0.01f, 0.3f);
    // Green Body
    drawRect(x + 0.01f, y + 0.18f, 0.15f, 0.1f, 0.0f, 0.4f, 0.2f);
    // Red Circle
    glColor3f(0.8f, 0.0f, 0.0f);
    drawCircle(x + 0.085f, y + 0.23f, 0.035f);
}

void drawZebraCrossing() {
    glColor3f(1.0f, 1.0f, 1.0f);
    // 3 lines moved to the right of the traffic light (which is at 0.3f)
    for (float i = 0.45f; i < 0.65f; i += 0.07f) {
        drawRect(i, -0.8f, 0.04f, 0.4f);
    }
}

void drawTrafficLight() {
    // Pole
    glColor3f(0.2f, 0.2f, 0.2f);
    drawRect(0.3f, -0.4f, 0.02f, 0.3f);
    // Box
    glColor3f(0.1f, 0.1f, 0.1f);
    drawRect(0.27f, -0.1f, 0.08f, 0.2f);
    // Lights
    glColor3f(1.0f, 0.0f, 0.0f); drawCircle(0.31f, 0.06f, 0.02f);
    glColor3f(1.0f, 1.0f, 0.0f); drawCircle(0.31f, 0.0f, 0.02f);
    glColor3f(0.0f, 1.0f, 0.0f); drawCircle(0.31f, -0.06f, 0.02f);
}

// ================= ENVIRONMENT =================
void drawSky() {
    if (isNight) glColor3f(0.03f, 0.03f, 0.12f);
    else glColor3f(0.45f, 0.75f, 1.0f);
    drawRect(-1, 0, 2, 1);
}

void drawGrass() {
    if (isNight) glColor3f(0.0f, 0.2f, 0.0f);
    else glColor3f(0.2f, 0.5f, 0.2f);
    drawRect(-1, -0.4f, 2, 0.4f);
}

void drawSun() {
    if (isNight) return;
    glColor3f(1.0f, 0.95f, 0.2f);
    drawCircle(0.7f, 0.75f, 0.08f);
}

void drawCloud(float x, float y) {
    glColor3f(1, 1, 1);
    drawCircle(x, y, 0.05f);
    drawCircle(x + 0.05f, y + 0.02f, 0.06f);
    drawCircle(x + 0.1f, y, 0.05f);
}

void drawBird(float x, float y) {
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(x, y); glVertex2f(x + 0.03f, y + 0.02f);
    glVertex2f(x + 0.03f, y + 0.02f); glVertex2f(x + 0.06f, y);
    glEnd();
}

void drawRain() {
    if (!isRaining) return;
    glColor3f(0.7f, 0.7f, 1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 100; i++) {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i], rainY[i] - 0.05f);
    }
    glEnd();
}

// ================= CITY & ROAD =================
void drawBuilding(float x, float w, float h) {
    if (isNight) glColor3f(0.15f, 0.15f, 0.2f);
    else glColor3f(0.55f, 0.55f, 0.6f);
    drawRect(x, -0.3f, w, h);
    for (float i = x + 0.02f; i < x + w - 0.02f; i += 0.04f) {
        for (float j = -0.25f; j < h - 0.35f; j += 0.07f) {
            if (isNight) glColor3f(1.0f, 0.9f, 0.4f);
            else glColor3f(0.2f, 0.2f, 0.25f);
            drawRect(i, j, 0.02f, 0.03f);
        }
    }
}

void drawRoad() {
    glColor3f(0.15f, 0.15f, 0.15f);
    drawRect(-1, -0.8f, 2, 0.4f);
    glColor3f(1, 1, 1);
    for (float i = -1; i < 1; i += 0.15f)
        drawRect(i, -0.6f, 0.08f, 0.01f);
}

void drawFootpath() {
    glColor3f(0.4f, 0.4f, 0.4f);
    drawRect(-1, -0.95f, 2, 0.15f);
    glColor3f(0.3f, 0.3f, 0.3f);
    for (float i = -1; i < 1; i += 0.2f)
        drawRect(i, -0.95f, 0.01f, 0.15f);
}

// ================= VEHICLES =================
void drawCar(float x) {
    glColor3f(0.8f, 0.1f, 0.1f);
    drawRect(x, -0.55f, 0.22f, 0.07f);
    drawRect(x + 0.05f, -0.5f, 0.12f, 0.04f);
    glColor3f(0, 0, 0);
    drawCircle(x + 0.05f, -0.56f, 0.02f);
    drawCircle(x + 0.18f, -0.56f, 0.02f);
}

void drawYellowTruck() {
    glPushMatrix();
    glTranslatef(carX2, -0.7f, 0);
    drawRect(-0.25, 0, 0.5, 0.2, 1.0, 0.9, 0.0);
    drawRect(0.1, 0.2, 0.15, 0.1, 1.0, 1.0, 0.0);
    drawRect(0.15, 0.22, 0.08, 0.05, 0.2, 0.2, 0.2);
    glColor3f(0, 0, 0);
    drawCircle(-0.15, 0, 0.06);
    drawCircle(0.15, 0, 0.06);
    glPopMatrix();
}

void drawPedestrian(float x) {
    float legOffset = sin(walkCycle) * 0.02f;
    glColor3f(0, 0, 0);
    drawCircle(x, -0.82f, 0.015f);
    glBegin(GL_LINES);
    glVertex2f(x, -0.835f); glVertex2f(x, -0.9f);
    glVertex2f(x, -0.9f); glVertex2f(x - 0.02f, -0.95f + legOffset);
    glVertex2f(x, -0.9f); glVertex2f(x + 0.02f, -0.95f - legOffset);
    glEnd();
}

void drawLamp() {
    float swing = sin(lampSwing) * 0.02f;
    glColor3f(0.25f, 0.25f, 0.25f);
    drawRect(-0.8f, -0.8f, 0.02f, 0.5f);
    glPushMatrix();
    glTranslatef(-0.79f + swing, -0.3f, 0);
    drawRect(0, 0, 0.06f, 0.03f);
    if (lampOn && isNight) {
        glColor3f(1.0f, 1.0f, 0.6f);
        glBegin(GL_TRIANGLES);
        glVertex2f(0.03f, 0); glVertex2f(-0.1f, -0.25f); glVertex2f(0.15f, -0.25f);
        glEnd();
    }
    glPopMatrix();
}

// ================= SCENE =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawSun();
    drawGrass();

    if (showClouds) {
        drawCloud(cloudX, 0.8f);
        drawCloud(cloudX + 0.3f, 0.75f);
    }

    if (showBirds) {
        drawBird(birdX, 0.85f);
        drawBird(birdX + 0.2f, 0.8f);
    }

    drawBuilding(-1.0f, 0.18f, 0.55f);
    drawBuilding(-0.8f, 0.22f, 0.7f);
    drawBuilding(-0.55f, 0.15f, 0.45f); // 3rd building from left
    drawBangladeshFlag(-0.55f, -0.3f); // Flag in front of 3rd building

    drawBuilding(-0.35f, 0.25f, 0.8f);
    drawBuilding(-0.05f, 0.2f, 0.6f);
    drawBuilding(0.2f, 0.28f, 0.75f);
    drawBuilding(0.52f, 0.2f, 0.5f);
    drawBuilding(0.75f, 0.18f, 0.65f);

    drawRoad();
    drawZebraCrossing();

    drawCar(carX);
    drawYellowTruck();

    drawFootpath();
    drawTrafficLight();
    drawPedestrian(pedX);
    drawLamp();

    drawRain();

    glutSwapBuffers();
}

void update(int) {
    carX += 0.01f; if (carX > 1.2f) carX = -1.2f;
    carX2 += 0.007f; if (carX2 > 1.2f) carX2 = -1.5f;
    pedX -= 0.004f; if (pedX < -1.2f) pedX = 1.2f;
    cloudX += 0.002f; if (cloudX > 1.5f) cloudX = -1.5f;
    birdX += 0.004f; if (birdX > 1.5f) birdX = -1.5f;

    for (int i = 0; i < 100; i++) {
        rainY[i] -= 0.05f;
        if (rainY[i] < -1.0f) rainY[i] = 1.0f;
    }

    walkCycle += 0.1f;
    lampSwing += 0.03f;
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 'd': case 'D': isNight = false; break;
        case 'n': case 'N': isNight = true; break;
        case 'l': case 'L': lampOn = !lampOn; break;
        case 'b': case 'B': showBirds = !showBirds; break;
        case 'c': case 'C': showClouds = !showClouds; break;
        case 'r': case 'R': isRaining = !isRaining; break;
        case 27: exit(0);
    }
}

void init() {
    glClearColor(0.5, 0.8, 1.0, 1.0);
    gluOrtho2D(-1, 1, -1, 1);
    for (int i = 0; i < 100; i++) {
        rainX[i] = (rand() % 200 - 100) / 100.0f;
        rainY[i] = (rand() % 200 - 100) / 100.0f;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("City Scene Final - Bangladesh Flag");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
