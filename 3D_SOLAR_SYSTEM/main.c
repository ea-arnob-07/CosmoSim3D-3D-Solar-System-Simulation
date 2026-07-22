/*
 * CosmoSim3D - 3D Solar System Simulation
 * ------------------------------------------------------------
 * Course-compatible implementation using:
 *   - C language
 *   - OpenGL fixed-function pipeline
 *   - FreeGLUT
 *   - GLU
 *
 * Build on MSYS2 MinGW64:
 *   gcc main.c -o CosmoSim3D.exe -std=c11 -O2 -Wall -Wextra \
 *       -lfreeglut -lopengl32 -lglu32 -lm
 *
 * The program intentionally follows the same overall structure as
 * a classroom GLUT example: init(), display(), timer callback,
 * keyboard callbacks, mouse callbacks, and glutMainLoop().
 */

#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define WINDOW_WIDTH  1100
#define WINDOW_HEIGHT 720
#define TIMER_MS      16
#define MAX_STARS     1400
#define MAX_ASTEROIDS 520
#define MAX_KUIPER    300
#define MAX_TRAIL     160
#define BODY_COUNT    10
#define DEG_TO_RAD(x) ((x) * (float)M_PI / 180.0f)

/* ------------------------------ Data types ------------------------------ */

typedef struct {
    const char *name;
    float orbitRadius;
    float visualRadius;
    float orbitSpeed;
    float rotationSpeed;
    float inclination;
    float phase;
    float color[3];
    float orbitColor[3];
    int hasRing;
    int hasAtmosphere;
} CelestialBody;

typedef struct {
    float x;
    float y;
    float z;
    float brightness;
    float size;
    float r;          /* tint red   */
    float g;          /* tint green */
    float b;          /* tint blue  */
} Star;

typedef struct {
    float angle;
    float radius;
    float height;
    float size;
    float shade;
} Asteroid;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

/* ------------------------------ Global state ---------------------------- */

static int windowWidth = WINDOW_WIDTH;
static int windowHeight = WINDOW_HEIGHT;
static int mainWindow = 0;

static float simulationTime = 0.0f;
static float simulationSpeed = 1.0f;
static int paused = 0;

static int showOrbits = 1;
static int showLabels = 1;
static int showStars = 1;
static int showAsteroids = 1;
static int showAtmospheres = 1;
static int showMoonOrbits = 1;
static int showComet = 1;
static int showHelp = 1;
static int showHud = 1;
static int showGrid = 0;
static int fullscreenMode = 0;
static int windowedWidth = WINDOW_WIDTH;
static int windowedHeight = WINDOW_HEIGHT;
static int windowedX = 70;
static int windowedY = 45;

static int selectedBody = 3; /* Earth */
static int cameraMode = 0;   /* 0=orbit, 1=follow, 2=top, 3=cinematic */
static float cameraYaw = 28.0f;
static float cameraPitch = 20.0f;
static float cameraDistance = 44.0f;
static float targetOffsetX = 0.0f;
static float targetOffsetY = 0.0f;
static float targetOffsetZ = 0.0f;

static int mouseLeftDown = 0;
static int mouseRightDown = 0;
static int lastMouseX = 0;
static int lastMouseY = 0;

static int lastFrameTime = 0;
static float fps = 0.0f;
static int fpsFrameCount = 0;
static int fpsLastTime = 0;

static Star stars[MAX_STARS];
static Asteroid asteroids[MAX_ASTEROIDS];
static Asteroid kuiperBelt[MAX_KUIPER];
static Vec3 cometTrail[MAX_TRAIL];
static int cometTrailHead = 0;
static int cometTrailCount = 0;

/* Sun + 8 planets + Pluto. Indexing is kept simple for number selection. */
static CelestialBody bodies[BODY_COUNT] = {
    {"Sun",     0.0f,  2.15f,  0.00f,  3.0f,  0.0f,   0.0f, {1.00f, 0.55f, 0.08f}, {1.00f, 0.55f, 0.10f}, 0, 0},
    {"Mercury", 4.0f,  0.28f,  4.15f, 14.0f,  7.0f,  20.0f, {0.58f, 0.55f, 0.50f}, {0.38f, 0.38f, 0.42f}, 0, 0},
    {"Venus",   5.6f,  0.52f,  3.10f, -7.0f,  3.4f,  75.0f, {0.91f, 0.65f, 0.28f}, {0.56f, 0.44f, 0.25f}, 0, 1},
    {"Earth",   7.3f,  0.58f,  2.55f, 20.0f,  0.0f, 140.0f, {0.10f, 0.38f, 0.92f}, {0.20f, 0.42f, 0.74f}, 0, 1},
    {"Mars",    9.3f,  0.42f,  2.05f, 18.0f,  1.8f, 220.0f, {0.82f, 0.24f, 0.10f}, {0.54f, 0.24f, 0.18f}, 0, 1},
    {"Jupiter", 13.0f, 1.18f,  1.08f, 35.0f,  1.3f,  30.0f, {0.74f, 0.53f, 0.32f}, {0.49f, 0.38f, 0.27f}, 0, 1},
    {"Saturn",  17.0f, 1.00f,  0.82f, 30.0f,  2.5f, 105.0f, {0.89f, 0.76f, 0.46f}, {0.54f, 0.47f, 0.30f}, 1, 1},
    {"Uranus",  21.0f, 0.78f,  0.58f,-24.0f,  0.8f, 190.0f, {0.39f, 0.82f, 0.89f}, {0.28f, 0.52f, 0.60f}, 1, 1},
    {"Neptune", 25.0f, 0.76f,  0.46f, 22.0f,  1.8f, 260.0f, {0.18f, 0.33f, 0.92f}, {0.22f, 0.34f, 0.64f}, 0, 1},
    {"Pluto",   28.5f, 0.23f,  0.32f, 10.0f, 17.0f, 330.0f, {0.65f, 0.57f, 0.48f}, {0.38f, 0.34f, 0.31f}, 0, 0}
};

/* ------------------------------ Math helpers ---------------------------- */

static float clampf(float value, float minimum, float maximum)
{
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

static float length3(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

static Vec3 vec3(float x, float y, float z)
{
    Vec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static Vec3 add3(Vec3 a, Vec3 b)
{
    return vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static Vec3 subtract3(Vec3 a, Vec3 b)
{
    return vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static Vec3 scale3(Vec3 v, float s)
{
    return vec3(v.x * s, v.y * s, v.z * s);
}

static Vec3 normalize3(Vec3 v)
{
    float len = length3(v.x, v.y, v.z);
    if (len < 0.00001f) return vec3(0.0f, 0.0f, 0.0f);
    return scale3(v, 1.0f / len);
}

static Vec3 cross3(Vec3 a, Vec3 b)
{
    return vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

static void setMaterial(float r, float g, float b, float shininess)
{
    GLfloat diffuse[]  = {r, g, b, 1.0f};
    GLfloat ambient[]  = {r * 0.24f, g * 0.24f, b * 0.24f, 1.0f};
    GLfloat specular[] = {0.42f, 0.42f, 0.42f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

/* ------------------------------ Body positions ------------------------- */

static Vec3 getBodyPosition(int index)
{
    if (index <= 0 || index >= BODY_COUNT) {
        return vec3(0.0f, 0.0f, 0.0f);
    }

    CelestialBody *body = &bodies[index];
    float angle = DEG_TO_RAD(body->phase + simulationTime * body->orbitSpeed * 12.0f);
    float inc = DEG_TO_RAD(body->inclination);
    float x = cosf(angle) * body->orbitRadius;
    float z = sinf(angle) * body->orbitRadius;
    float y = sinf(angle) * sinf(inc) * body->orbitRadius * 0.55f;

    /* Rotate the orbit plane slightly around the X-axis. */
    float rotatedY = y * cosf(inc) - z * sinf(inc) * 0.18f;
    float rotatedZ = y * sinf(inc) + z * cosf(inc);
    return vec3(x, rotatedY, rotatedZ);
}

static Vec3 getMoonPosition(Vec3 planetPos, float orbitRadius, float speed, float phase, float inclination)
{
    float angle = DEG_TO_RAD(phase + simulationTime * speed * 22.0f);
    float inc = DEG_TO_RAD(inclination);
    return vec3(
        planetPos.x + cosf(angle) * orbitRadius,
        planetPos.y + sinf(angle) * sinf(inc) * orbitRadius,
        planetPos.z + sinf(angle) * orbitRadius
    );
}

/* ------------------------------ Text drawing --------------------------- */

static void drawBitmapText2D(float x, float y, void *font, const char *text)
{
    const unsigned char *p;
    glRasterPos2f(x, y);
    for (p = (const unsigned char *)text; *p; ++p) {
        glutBitmapCharacter(font, *p);
    }
}

static int bitmapTextWidth(void *font, const char *text)
{
    int width = 0;
    const unsigned char *p;
    for (p = (const unsigned char *)text; *p; ++p) {
        width += glutBitmapWidth(font, *p);
    }
    return width;
}

static void beginOverlay(void)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, (double)windowWidth, 0.0, (double)windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
}

static void endOverlay(void)
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

static void drawPanel(float x, float y, float width, float height, float alpha)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.02f, 0.035f, 0.075f, alpha);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();

    glColor4f(0.20f, 0.52f, 0.92f, 0.58f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
    glDisable(GL_BLEND);
}

/* ------------------------------ Scene drawing -------------------------- */

static void drawStars(void)
{
    int i;
    if (!showStars) return;

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    /* Draw large bright stars first */
    glPointSize(2.8f);
    glBegin(GL_POINTS);
    for (i = 0; i < MAX_STARS; ++i) {
        if (stars[i].size >= 2.2f) {
            float b = stars[i].brightness;
            glColor4f(b * stars[i].r, b * stars[i].g, b * stars[i].b, 0.95f);
            glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        }
    }
    glEnd();

    /* Draw medium stars */
    glPointSize(1.8f);
    glBegin(GL_POINTS);
    for (i = 0; i < MAX_STARS; ++i) {
        if (stars[i].size >= 1.4f && stars[i].size < 2.2f) {
            float b = stars[i].brightness;
            glColor4f(b * stars[i].r, b * stars[i].g, b * stars[i].b, 0.88f);
            glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        }
    }
    glEnd();

    /* Draw small dim stars */
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for (i = 0; i < MAX_STARS; ++i) {
        if (stars[i].size < 1.4f) {
            float b = stars[i].brightness * 0.75f;
            glColor4f(b * stars[i].r, b * stars[i].g, b * stars[i].b, 0.70f);
            glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        }
    }
    glEnd();

    glPointSize(1.0f);
    glDisable(GL_BLEND);
    glDisable(GL_POINT_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

static void drawReferenceGrid(void)
{
    int i;
    if (!showGrid) return;

    glDisable(GL_LIGHTING);
    glColor4f(0.16f, 0.30f, 0.48f, 0.35f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (i = -30; i <= 30; i += 2) {
        glVertex3f((float)i, -2.4f, -30.0f);
        glVertex3f((float)i, -2.4f,  30.0f);
        glVertex3f(-30.0f, -2.4f, (float)i);
        glVertex3f( 30.0f, -2.4f, (float)i);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

static void drawOrbitPath(int index)
{
    int i;
    CelestialBody *body;
    if (!showOrbits || index <= 0 || index >= BODY_COUNT) return;

    body = &bodies[index];
    glDisable(GL_LIGHTING);
    glColor4f(body->orbitColor[0], body->orbitColor[1], body->orbitColor[2],
              index == selectedBody ? 0.92f : 0.35f);
    glLineWidth(index == selectedBody ? 1.8f : 1.0f);

    glBegin(GL_LINE_LOOP);
    for (i = 0; i < 160; ++i) {
        float angle = (float)(2.0 * M_PI * i / 160.0);
        float inc = DEG_TO_RAD(body->inclination);
        float x = cosf(angle) * body->orbitRadius;
        float z = sinf(angle) * body->orbitRadius;
        float y = sinf(angle) * sinf(inc) * body->orbitRadius * 0.55f;
        float rotatedY = y * cosf(inc) - z * sinf(inc) * 0.18f;
        float rotatedZ = y * sinf(inc) + z * cosf(inc);
        glVertex3f(x, rotatedY, rotatedZ);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

static void drawCircleOrbit(Vec3 center, float radius, float inclination, float alpha)
{
    int i;
    if (!showMoonOrbits) return;
    glDisable(GL_LIGHTING);
    glColor4f(0.58f, 0.65f, 0.78f, alpha);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < 72; ++i) {
        float a = (float)(2.0 * M_PI * i / 72.0);
        glVertex3f(
            center.x + cosf(a) * radius,
            center.y + sinf(a) * sinf(DEG_TO_RAD(inclination)) * radius,
            center.z + sinf(a) * radius
        );
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

static void drawSunGlow(void)
{
    int i;
    float sunR  = bodies[0].visualRadius;
    float pulse = 1.0f + 0.035f * sinf(simulationTime * 3.4f);

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    /* White-hot inner core shimmer */
    glColor4f(1.0f, 0.97f, 0.82f, 0.30f * pulse);
    glutSolidSphere(sunR * 1.04f, 40, 24);

    /* Layered orange/yellow halos (8 layers) */
    for (i = 0; i < 8; ++i) {
        float alpha  = 0.11f - i * 0.011f;
        float radius = sunR * (1.12f + i * 0.22f) * pulse;
        float g      = fmaxf(0.18f, 0.44f - i * 0.032f);
        float b      = fmaxf(0.0f,  0.07f - i * 0.009f);
        if (alpha <= 0.0f) break;
        glColor4f(1.0f, g, b, alpha);
        glutSolidSphere(radius, 32, 18);
    }

    /* Animated corona ray lines */
    {
        float baseR  = sunR * 1.55f;
        float outerR = sunR * 4.0f;
        int   nrays  = 22;
        float offset = simulationTime * 0.06f;
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        for (i = 0; i < nrays; ++i) {
            float a   = (float)(2.0 * M_PI * i / nrays) + offset;
            float len = outerR * (0.76f + 0.24f * sinf(simulationTime * 2.8f + i * 1.43f));
            float alp = 0.13f + 0.07f * sinf(simulationTime * 2.0f + i * 0.85f);
            glColor4f(1.0f, 0.86f, 0.28f, alp);
            glVertex3f(cosf(a) * baseR, sinf(a) * 0.52f * baseR, 0.0f);
            glColor4f(1.0f, 0.40f, 0.04f, 0.0f);
            glVertex3f(cosf(a) * len,   sinf(a) * 0.52f * len,   0.0f);
        }
        /* Second ring of shorter rays offset by half a step */
        for (i = 0; i < nrays; ++i) {
            float a   = (float)(2.0 * M_PI * (i + 0.5f) / nrays) - offset * 0.7f;
            float len = sunR * (2.2f + 0.5f * sinf(simulationTime * 3.5f + i * 2.1f));
            float alp = 0.08f + 0.05f * sinf(simulationTime * 1.5f + i);
            glColor4f(1.0f, 0.72f, 0.18f, alp);
            glVertex3f(cosf(a) * baseR * 0.92f, sinf(a) * 0.45f * baseR, 0.0f);
            glColor4f(1.0f, 0.36f, 0.02f, 0.0f);
            glVertex3f(cosf(a) * len,            sinf(a) * 0.45f * len,   0.0f);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void drawSaturnRing(float innerRadius, float outerRadius, float tilt)
{
    int i;
    glPushMatrix();
    glRotatef(tilt, 1.0f, 0.0f, 0.0f);
    glRotatef(-12.0f, 0.0f, 0.0f, 1.0f);

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 160; ++i) {
        float a = (float)(2.0 * M_PI * i / 160.0);
        float c = cosf(a);
        float s = sinf(a);
        float stripe = 0.72f + 0.18f * sinf(a * 17.0f);
        glColor4f(0.76f * stripe, 0.66f * stripe, 0.42f * stripe, 0.72f);
        glVertex3f(c * outerRadius, 0.0f, s * outerRadius);
        glColor4f(0.64f * stripe, 0.54f * stripe, 0.34f * stripe, 0.46f);
        glVertex3f(c * innerRadius, 0.0f, s * innerRadius);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

static void drawAtmosphere(float radius, float r, float g, float b)
{
    if (!showAtmospheres) return;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(r, g, b, 0.16f);
    glutSolidSphere(radius * 1.055f, 32, 20);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void drawSelectedHalo(float radius)
{
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(0.20f, 0.76f, 1.0f, 0.90f);
    glLineWidth(2.0f);
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutWireTorus(0.018, radius * 1.55, 8, 72);
    glPopMatrix();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void drawEarthAtmosphere(float radius)
{
    if (!showAtmospheres) return;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    /* Deep blue inner atmosphere */
    glColor4f(0.08f, 0.42f, 0.95f, 0.22f);
    glutSolidSphere(radius * 1.050f, 36, 22);
    /* Cyan mid-layer haze */
    glColor4f(0.28f, 0.70f, 1.0f, 0.11f);
    glutSolidSphere(radius * 1.076f, 32, 20);
    /* Thin outer limb glow */
    glColor4f(0.55f, 0.84f, 1.0f, 0.05f);
    glutSolidSphere(radius * 1.105f, 28, 18);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void drawPlanetSurfaceDetails(int index)
{
    /* Low-cost stylized details built with legacy OpenGL primitives. */
    if (index == 3) { /* Earth: animated cloud layers over coloured sphere */
        float cloudRot = simulationTime * 7.0f;
        float R = bodies[index].visualRadius;

        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        /* Primary cloud layer - solid translucent sphere */
        glPushMatrix();
        glRotatef(cloudRot, 0.0f, 1.0f, 0.0f);
        glRotatef(9.0f, 0.0f, 0.0f, 1.0f);
        glColor4f(0.95f, 0.97f, 1.0f, 0.18f);
        glutSolidSphere(R * 1.020f, 32, 20);
        glColor4f(0.90f, 0.94f, 1.0f, 0.12f);
        glutWireSphere(R * 1.027f, 16, 9);
        glPopMatrix();

        /* Secondary cloud layer - counter-rotating for depth */
        glPushMatrix();
        glRotatef(-cloudRot * 0.55f + 55.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-15.0f, 0.0f, 0.0f, 1.0f);
        glColor4f(0.88f, 0.93f, 1.0f, 0.09f);
        glutWireSphere(R * 1.016f, 14, 8);
        glPopMatrix();

        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    } else if (index == 5) { /* Jupiter band rings */
        int band;
        glDisable(GL_LIGHTING);
        for (band = -3; band <= 3; ++band) {
            float y = band * 0.17f;
            float ringRadius = sqrtf(fmaxf(0.01f,
                bodies[index].visualRadius * bodies[index].visualRadius - y * y));
            glColor4f(0.94f, 0.76f - fabsf((float)band) * 0.04f, 0.50f, 0.55f);
            glPushMatrix();
            glTranslatef(0.0f, y, 0.0f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glutWireTorus(0.012, ringRadius, 6, 52);
            glPopMatrix();
        }
        glEnable(GL_LIGHTING);
    }
}

/* ----- Earth: per-vertex continent colour map ----- */

static void getEarthSurfaceColor(float latDeg, float lonDeg, float *r, float *g, float *b)
{
    float noise;

    /* Normalize longitude to [0, 360) */
    while (lonDeg < 0.0f)    lonDeg += 360.0f;
    while (lonDeg >= 360.0f) lonDeg -= 360.0f;

    /* Organic coastline noise (prevents perfectly rectangular patches) */
    noise = 3.5f * sinf(latDeg * 0.41f) * cosf(lonDeg * 0.36f);

    /* Default: deep ocean */
    *r = 0.05f;  *g = 0.24f;  *b = 0.80f;

    /* Polar ice caps with gradual fade */
    if (latDeg > 68.0f + noise * 0.5f) {
        float t = (latDeg - 68.0f) / 14.0f;
        if (t > 1.0f) t = 1.0f;
        *r = 0.05f + t * 0.85f;
        *g = 0.24f + t * 0.70f;
        *b = 0.80f + t * 0.20f;
        return;
    }
    if (latDeg < -60.0f - noise * 0.4f) {
        float t = (-latDeg - 60.0f) / 14.0f;
        if (t > 1.0f) t = 1.0f;
        *r = 0.05f + t * 0.88f;
        *g = 0.24f + t * 0.72f;
        *b = 0.80f + t * 0.20f;
        return;
    }

    /* Shallow/tropical ocean highlights */
    if ((lonDeg >= 340.0f || lonDeg <= 36.0f) && latDeg >= 30.0f && latDeg <= 46.0f)
    { *r = 0.07f; *g = 0.36f; *b = 0.86f; } /* Mediterranean */
    if (lonDeg >= 270.0f && lonDeg <= 295.0f && latDeg >= 10.0f && latDeg <= 25.0f)
    { *r = 0.05f; *g = 0.46f; *b = 0.88f; } /* Caribbean */

    /* ---- Land patches ---- */

    /* North America */
    if (lonDeg >= 222.0f && lonDeg <= 305.0f + noise && latDeg >= -2.0f && latDeg <= 73.0f) {
        if (latDeg >= 18.0f && latDeg <= 32.0f && lonDeg >= 245.0f && lonDeg <= 275.0f)
            { *r = 0.72f; *g = 0.55f; *b = 0.20f; } /* SW desert / Mexico */
        else if (latDeg >= 55.0f)
            { *r = 0.20f; *g = 0.44f; *b = 0.18f; } /* boreal / tundra */
        else
            { *r = 0.14f; *g = 0.52f; *b = 0.16f; } /* temperate green */
        return;
    }

    /* South America */
    if (lonDeg >= 225.0f && lonDeg <= 298.0f && latDeg >= -56.0f && latDeg <= -2.0f) {
        if (latDeg >= -15.0f && latDeg <= -1.0f && lonDeg <= 265.0f)
            { *r = 0.07f; *g = 0.46f; *b = 0.10f; } /* Amazon */
        else if (latDeg <= -40.0f)
            { *r = 0.26f; *g = 0.42f; *b = 0.20f; } /* Patagonia */
        else
            { *r = 0.18f; *g = 0.50f; *b = 0.16f; }
        return;
    }

    /* Greenland */
    if (lonDeg >= 300.0f && lonDeg <= 345.0f && latDeg >= 60.0f && latDeg <= 85.0f)
        { *r = 0.80f; *g = 0.90f; *b = 0.98f; return; }

    /* Europe */
    if ((lonDeg >= 340.0f || lonDeg <= 40.0f) && latDeg >= 36.0f && latDeg <= 72.0f + noise) {
        *r = 0.20f; *g = 0.54f; *b = 0.20f;
        if (latDeg >= 60.0f) { *r = 0.22f; *g = 0.48f; *b = 0.22f; } /* Scandinavia */
        return;
    }

    /* Africa */
    if ((lonDeg >= 340.0f || lonDeg <= 52.0f) && latDeg >= -36.0f + noise && latDeg <= 38.0f) {
        if (latDeg >= 15.0f && latDeg <= 34.0f)
            { *r = 0.82f; *g = 0.66f; *b = 0.22f; } /* Sahara */
        else if (latDeg >= -5.0f && latDeg <= 10.0f && (lonDeg >= 340.0f || lonDeg <= 30.0f))
            { *r = 0.08f; *g = 0.44f; *b = 0.10f; } /* Congo rainforest */
        else if (latDeg <= -20.0f)
            { *r = 0.54f; *g = 0.48f; *b = 0.22f; } /* Kalahari / savanna */
        else
            { *r = 0.22f; *g = 0.50f; *b = 0.18f; }
        return;
    }

    /* Arabian Peninsula */
    if (lonDeg >= 36.0f && lonDeg <= 60.0f && latDeg >= 12.0f && latDeg <= 32.0f)
        { *r = 0.82f; *g = 0.66f; *b = 0.24f; return; }

    /* India */
    if (lonDeg >= 65.0f && lonDeg <= 90.0f && latDeg >= 8.0f && latDeg <= 36.0f) {
        if (latDeg >= 22.0f && latDeg <= 32.0f)
            { *r = 0.66f; *g = 0.54f; *b = 0.24f; } /* Thar desert */
        else
            { *r = 0.18f; *g = 0.50f; *b = 0.16f; } /* green India */
        return;
    }

    /* Asia (main body) */
    if (lonDeg >= 40.0f && lonDeg <= 145.0f && latDeg >= 20.0f && latDeg <= 75.0f) {
        if (lonDeg >= 82.0f && lonDeg <= 122.0f && latDeg >= 38.0f && latDeg <= 50.0f)
            { *r = 0.72f; *g = 0.60f; *b = 0.26f; } /* Gobi / Central Asia */
        else if (latDeg >= 60.0f)
            { *r = 0.18f; *g = 0.42f; *b = 0.16f; } /* Siberian taiga */
        else
            { *r = 0.16f; *g = 0.50f; *b = 0.18f; }
        return;
    }

    /* Southeast Asia + Indonesia */
    if (lonDeg >= 95.0f && lonDeg <= 155.0f && latDeg >= -10.0f && latDeg <= 22.0f)
        { *r = 0.10f; *g = 0.46f; *b = 0.12f; return; } /* tropical forest */

    /* Australia */
    if (lonDeg >= 113.0f && lonDeg <= 154.0f && latDeg >= -40.0f && latDeg <= -10.0f + noise) {
        if (latDeg >= -30.0f)
            { *r = 0.70f; *g = 0.50f; *b = 0.18f; } /* Outback red-brown */
        else
            { *r = 0.26f; *g = 0.50f; *b = 0.20f; } /* coastal green */
        return;
    }

    /* New Zealand */
    if (lonDeg >= 166.0f && lonDeg <= 178.0f && latDeg >= -47.0f && latDeg <= -34.0f)
        { *r = 0.18f; *g = 0.52f; *b = 0.18f; return; }
}

static void drawEarthSphere(float radius)
{
    /* Custom tessellated sphere where each vertex is coloured according to
       an approximate continent map.  Runs inside the planet push-matrix so
       the colours rotate naturally with the planet. */
    int slices = 52, stacks = 34;
    int i, j;
    GLfloat specular[] = {0.28f, 0.32f, 0.40f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 34.0f);
    GLfloat ambient[] = {0.04f, 0.06f, 0.10f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);

    for (j = 0; j < stacks; ++j) {
        float lat0    = (float)M_PI * (-0.5f + (float)j        / (float)stacks);
        float lat1    = (float)M_PI * (-0.5f + (float)(j + 1) / (float)stacks);
        float y0  = sinf(lat0),  y1  = sinf(lat1);
        float xr0 = cosf(lat0),  xr1 = cosf(lat1);
        float ld0 = lat0 * 180.0f / (float)M_PI;
        float ld1 = lat1 * 180.0f / (float)M_PI;

        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= slices; ++i) {
            float lon = 2.0f * (float)M_PI * (float)i / (float)slices;
            float lnd = lon * 180.0f / (float)M_PI;
            float c   = cosf(lon),  s = sinf(lon);
            float cr, cg, cb;

            getEarthSurfaceColor(ld0, lnd, &cr, &cg, &cb);
            glColor3f(cr, cg, cb);
            glNormal3f(xr0 * c, y0, xr0 * s);
            glVertex3f(radius * xr0 * c, radius * y0, radius * xr0 * s);

            getEarthSurfaceColor(ld1, lnd, &cr, &cg, &cb);
            glColor3f(cr, cg, cb);
            glNormal3f(xr1 * c, y1, xr1 * s);
            glVertex3f(radius * xr1 * c, radius * y1, radius * xr1 * s);
        }
        glEnd();
    }
}

static void drawBody(int index)
{
    CelestialBody *body = &bodies[index];
    Vec3 position = getBodyPosition(index);

    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);

    if (index == 0) {
        drawSunGlow();
        glDisable(GL_LIGHTING);
        glColor3f(body->color[0], body->color[1], body->color[2]);
        glRotatef(simulationTime * body->rotationSpeed * 18.0f, 0.0f, 1.0f, 0.0f);
        glutSolidSphere(body->visualRadius, 48, 30);
        glEnable(GL_LIGHTING);
    } else {
        glRotatef(-body->inclination, 0.0f, 0.0f, 1.0f);
        glRotatef(simulationTime * body->rotationSpeed * 18.0f, 0.0f, 1.0f, 0.0f);
        if (index == 3) {
            drawEarthSphere(body->visualRadius); /* per-vertex continent map */
        } else {
            setMaterial(body->color[0], body->color[1], body->color[2], index == 8 ? 70.0f : 28.0f);
            glutSolidSphere(body->visualRadius, 38, 24);
        }

        drawPlanetSurfaceDetails(index);

        if (body->hasAtmosphere) {
            if (index == 2) drawAtmosphere(body->visualRadius, 1.0f, 0.72f, 0.25f);
            else if (index == 3) drawEarthAtmosphere(body->visualRadius); /* multi-layer */
            else if (index == 4) drawAtmosphere(body->visualRadius, 0.92f, 0.28f, 0.10f);
            else if (index == 7) drawAtmosphere(body->visualRadius, 0.20f, 0.90f, 0.95f);
            else if (index == 8) drawAtmosphere(body->visualRadius, 0.18f, 0.34f, 1.0f);
            else drawAtmosphere(body->visualRadius, body->color[0], body->color[1], body->color[2]);
        }

        if (body->hasRing) {
            if (index == 6) drawSaturnRing(body->visualRadius * 1.35f, body->visualRadius * 2.20f, 22.0f);
            if (index == 7) drawSaturnRing(body->visualRadius * 1.30f, body->visualRadius * 1.72f, 88.0f);
        }
    }

    if (selectedBody == index) {
        drawSelectedHalo(body->visualRadius);
    }

    glPopMatrix();
}

static void drawMoon3D(Vec3 planetPos, float orbitRadius, float radius,
                       float speed, float phase, float inclination,
                       float r, float g, float b)
{
    Vec3 moonPos = getMoonPosition(planetPos, orbitRadius, speed, phase, inclination);
    drawCircleOrbit(planetPos, orbitRadius, inclination, 0.28f);

    glPushMatrix();
    glTranslatef(moonPos.x, moonPos.y, moonPos.z);
    setMaterial(r, g, b, 16.0f);
    glutSolidSphere(radius, 22, 14);
    glPopMatrix();
}

static void drawMoonLabel(Vec3 planetPos, float orbitRadius, float speed,
                          float phase, float inclination, const char *name,
                          const GLdouble model[16],
                          const GLdouble projection[16],
                          const GLint viewport[4])
{
    Vec3 moonPos = getMoonPosition(planetPos, orbitRadius, speed, phase, inclination);
    GLdouble sx, sy, sz;
    if (gluProject(moonPos.x, moonPos.y, moonPos.z,
                   model, projection, viewport, &sx, &sy, &sz) == GL_TRUE) {
        if (sz >= 0.0 && sz <= 1.0 && sx >= 0.0 && sx <= windowWidth &&
            sy >= 0.0 && sy <= windowHeight) {
            glColor3f(0.62f, 0.80f, 0.58f);
            drawBitmapText2D((float)sx + 5.0f, (float)sy + 5.0f,
                             GLUT_BITMAP_HELVETICA_10, name);
        }
    }
}

static void drawMoons(void)
{
    GLdouble model[16], projection[16];
    GLint viewport[4];
    Vec3 earth   = getBodyPosition(3);
    Vec3 mars    = getBodyPosition(4);
    Vec3 jupiter = getBodyPosition(5);
    Vec3 saturn  = getBodyPosition(6);
    Vec3 neptune = getBodyPosition(8);

    /* --- 3D moon spheres and orbit rings --- */
    drawMoon3D(earth,   1.05f, 0.14f, 4.6f,  20.0f,  8.0f, 0.72f, 0.72f, 0.68f);
    drawMoon3D(mars,    0.72f, 0.07f, 7.5f, 110.0f, 12.0f, 0.62f, 0.52f, 0.44f);
    drawMoon3D(mars,    0.95f, 0.05f, 4.8f, 240.0f,  5.0f, 0.52f, 0.47f, 0.42f);
    drawMoon3D(jupiter, 1.65f, 0.15f, 3.3f,  40.0f,  3.0f, 0.76f, 0.70f, 0.55f);
    drawMoon3D(jupiter, 2.05f, 0.13f, 2.6f, 160.0f,  7.0f, 0.73f, 0.66f, 0.53f);
    drawMoon3D(jupiter, 2.45f, 0.16f, 2.0f, 275.0f,  2.0f, 0.63f, 0.58f, 0.50f);
    drawMoon3D(saturn,  1.90f, 0.14f, 2.2f,  90.0f,  6.0f, 0.82f, 0.72f, 0.50f);
    drawMoon3D(neptune, 1.30f, 0.10f, 3.0f, 200.0f, 14.0f, 0.55f, 0.63f, 0.72f);

    /* --- 2D moon labels overlay --- */
    if (!showLabels) return;
    glGetDoublev(GL_MODELVIEW_MATRIX, model);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetIntegerv(GL_VIEWPORT, viewport);
    beginOverlay();
    drawMoonLabel(earth,   1.05f, 4.6f,  20.0f,  8.0f, "Moon",     model, projection, viewport);
    drawMoonLabel(mars,    0.72f, 7.5f, 110.0f, 12.0f, "Phobos",   model, projection, viewport);
    drawMoonLabel(mars,    0.95f, 4.8f, 240.0f,  5.0f, "Deimos",   model, projection, viewport);
    drawMoonLabel(jupiter, 1.65f, 3.3f,  40.0f,  3.0f, "Io",       model, projection, viewport);
    drawMoonLabel(jupiter, 2.05f, 2.6f, 160.0f,  7.0f, "Europa",   model, projection, viewport);
    drawMoonLabel(jupiter, 2.45f, 2.0f, 275.0f,  2.0f, "Ganymede", model, projection, viewport);
    drawMoonLabel(saturn,  1.90f, 2.2f,  90.0f,  6.0f, "Titan",    model, projection, viewport);
    drawMoonLabel(neptune, 1.30f, 3.0f, 200.0f, 14.0f, "Triton",   model, projection, viewport);
    endOverlay();
}

static void drawAsteroidBelt(void)
{
    int i;
    if (!showAsteroids) return;

    glDisable(GL_LIGHTING);
    glEnable(GL_POINT_SMOOTH);
    glBegin(GL_POINTS);
    for (i = 0; i < MAX_ASTEROIDS; ++i) {
        float a = asteroids[i].angle + simulationTime * 0.12f;
        float x = cosf(a) * asteroids[i].radius;
        float z = sinf(a) * asteroids[i].radius;
        float y = asteroids[i].height + sinf(a * 3.0f) * 0.08f;
        float shade = asteroids[i].shade;
        glColor3f(shade * 0.78f, shade * 0.68f, shade * 0.55f);
        glVertex3f(x, y, z);
    }
    glEnd();
    glDisable(GL_POINT_SMOOTH);
    glEnable(GL_LIGHTING);
}

static void drawKuiperBelt(void)
{
    /* Sparse icy debris ring beyond Neptune (30-42 AU scale units) */
    int i;
    glDisable(GL_LIGHTING);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for (i = 0; i < MAX_KUIPER; ++i) {
        float a = kuiperBelt[i].angle + simulationTime * 0.032f;
        float x = cosf(a) * kuiperBelt[i].radius;
        float z = sinf(a) * kuiperBelt[i].radius;
        float y = kuiperBelt[i].height;
        float shade = kuiperBelt[i].shade;
        /* Icy blue-grey tint, dimmer than asteroids */
        glColor3f(shade * 0.55f, shade * 0.60f, shade * 0.72f);
        glVertex3f(x, y, z);
    }
    glEnd();
    glPointSize(1.0f);
    glDisable(GL_POINT_SMOOTH);
    glEnable(GL_LIGHTING);
}

static Vec3 getCometPosition(void)
{
    float a = simulationTime * 0.26f;
    float radius = 24.0f;
    float x = cosf(a) * radius - 2.0f;
    float z = sinf(a) * radius * 0.48f;
    float y = sinf(a * 0.72f) * 7.0f + 3.0f;
    return vec3(x, y, z);
}

static void updateCometTrail(void)
{
    Vec3 p;
    if (!showComet || paused) return;
    p = getCometPosition();
    cometTrail[cometTrailHead] = p;
    cometTrailHead = (cometTrailHead + 1) % MAX_TRAIL;
    if (cometTrailCount < MAX_TRAIL) cometTrailCount++;
}

static void drawComet(void)
{
    int i;
    Vec3 p;
    if (!showComet) return;

    p = getCometPosition();

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    glPointSize(3.0f);
    glBegin(GL_POINTS);
    for (i = 0; i < cometTrailCount; ++i) {
        int index = (cometTrailHead - 1 - i + MAX_TRAIL) % MAX_TRAIL;
        float alpha = 1.0f - (float)i / (float)MAX_TRAIL;
        glColor4f(0.42f, 0.72f, 1.0f, alpha * 0.72f);
        glVertex3f(cometTrail[index].x, cometTrail[index].y, cometTrail[index].z);
    }
    glEnd();

    glPushMatrix();
    glTranslatef(p.x, p.y, p.z);
    glColor4f(0.85f, 0.96f, 1.0f, 1.0f);
    glutSolidSphere(0.20f, 18, 12);
    glColor4f(0.35f, 0.72f, 1.0f, 0.30f);
    glutSolidSphere(0.34f, 18, 12);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

/* ------------------------------ Labels and HUD ------------------------- */

static void drawWorldLabel(Vec3 position, const char *text, float r, float g, float b,
                           const GLdouble model[16],
                           const GLdouble projection[16],
                           const GLint viewport[4])
{
    GLdouble sx, sy, sz;

    if (gluProject(position.x, position.y, position.z,
                   model, projection, viewport, &sx, &sy, &sz) == GL_TRUE) {
        if (sz >= 0.0 && sz <= 1.0 && sx >= 0.0 && sx <= windowWidth &&
            sy >= 0.0 && sy <= windowHeight) {
            glColor3f(r, g, b);
            drawBitmapText2D((float)sx + 7.0f, (float)sy + 7.0f,
                             GLUT_BITMAP_HELVETICA_12, text);
        }
    }
}

static void drawLabels(void)
{
    int i;
    GLdouble model[16], projection[16];
    GLint viewport[4];

    if (!showLabels) return;

    /* Capture the 3D matrices before switching to the 2D overlay. */
    glGetDoublev(GL_MODELVIEW_MATRIX, model);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetIntegerv(GL_VIEWPORT, viewport);

    beginOverlay();
    for (i = 0; i < BODY_COUNT; ++i) {
        Vec3 p = getBodyPosition(i);
        float c = (i == selectedBody) ? 1.0f : 0.78f;
        drawWorldLabel(p, bodies[i].name, c, c,
                       i == selectedBody ? 0.35f : 0.92f,
                       model, projection, viewport);
    }
    endOverlay();
}

static const char *cameraModeName(void)
{
    switch (cameraMode) {
        case 0: return "Orbit Camera";
        case 1: return "Follow Selected";
        case 2: return "Top View";
        case 3: return "Cinematic";
        default: return "Camera";
    }
}

static void drawHud(void)
{
    char buffer[256];
    float panelWidth = 330.0f;
    float panelHeight = 118.0f;

    if (!showHud) return;
    beginOverlay();

    drawPanel(14.0f, windowHeight - panelHeight - 14.0f, panelWidth, panelHeight, 0.70f);

    glColor3f(0.35f, 0.78f, 1.0f);
    drawBitmapText2D(28.0f, windowHeight - 38.0f,
                     GLUT_BITMAP_HELVETICA_18, "COSMOSIM 3D");

    glColor3f(0.88f, 0.92f, 1.0f);
    snprintf(buffer, sizeof(buffer), "Selected: %s", bodies[selectedBody].name);
    drawBitmapText2D(28.0f, windowHeight - 62.0f,
                     GLUT_BITMAP_HELVETICA_12, buffer);

    snprintf(buffer, sizeof(buffer), "Camera: %s", cameraModeName());
    drawBitmapText2D(28.0f, windowHeight - 80.0f,
                     GLUT_BITMAP_HELVETICA_12, buffer);

    snprintf(buffer, sizeof(buffer), "Speed: %.2fx    FPS: %.0f    %s",
             simulationSpeed, fps, paused ? "PAUSED" : "RUNNING");
    drawBitmapText2D(28.0f, windowHeight - 98.0f,
                     GLUT_BITMAP_HELVETICA_12, buffer);

    glColor3f(0.58f, 0.72f, 0.88f);
    drawBitmapText2D(28.0f, windowHeight - 116.0f,
                     GLUT_BITMAP_HELVETICA_10,
                     "F1 Help | F11 Fullscreen | H HUD | Esc Exit");

    /* Selected body indicator at bottom center. */
    snprintf(buffer, sizeof(buffer), "%s", bodies[selectedBody].name);
    {
        int textWidth = bitmapTextWidth(GLUT_BITMAP_HELVETICA_18, buffer);
        float x = (windowWidth - textWidth) * 0.5f;
        drawPanel(x - 18.0f, 18.0f, (float)textWidth + 36.0f, 38.0f, 0.54f);
        glColor3f(0.95f, 0.96f, 1.0f);
        drawBitmapText2D(x, 31.0f, GLUT_BITMAP_HELVETICA_18, buffer);
    }

    endOverlay();
}

static void drawHelpPanel(void)
{
    const char *leftColumn[] = {
        "Mouse drag", "Mouse wheel", "Space", "+ / -", "R", "0 - 9",
        "Left / Right", "C", "F", "T", "V", "W A S D", "Q / E"
    };
    const char *leftAction[] = {
        "Rotate camera", "Zoom in / out", "Pause / resume", "Simulation speed",
        "Reset scene", "Select Sun / planets", "Previous / next body",
        "Cycle camera mode", "Follow selected body", "Top view", "Orbit view",
        "Move camera target", "Move target down / up"
    };
    const char *rightColumn[] = {
        "O", "L", "B", "N", "K", "J", "G", "M", "F11", "H", "F1", "Esc"
    };
    const char *rightAction[] = {
        "Toggle orbit paths", "Toggle labels", "Toggle asteroid belt",
        "Toggle atmospheres", "Toggle moon orbits", "Toggle star field",
        "Toggle reference grid", "Toggle comet", "Toggle fullscreen",
        "Toggle HUD", "Toggle this help", "Exit program"
    };
    int i;
    float width = 760.0f;
    float height = 390.0f;
    float x = (windowWidth - width) * 0.5f;
    float y = (windowHeight - height) * 0.5f;

    if (!showHelp) return;
    beginOverlay();

    drawPanel(x, y, width, height, 0.88f);
    glColor3f(0.36f, 0.80f, 1.0f);
    drawBitmapText2D(x + 24.0f, y + height - 35.0f,
                     GLUT_BITMAP_HELVETICA_18, "CONTROLS AND SHORTCUTS");

    glColor3f(0.72f, 0.80f, 0.94f);
    drawBitmapText2D(x + 24.0f, y + height - 58.0f,
                     GLUT_BITMAP_HELVETICA_12,
                     "FreeGLUT + Legacy OpenGL | Cursor always remains visible");

    for (i = 0; i < 13; ++i) {
        float rowY = y + height - 92.0f - i * 21.0f;
        glColor3f(0.38f, 0.80f, 1.0f);
        drawBitmapText2D(x + 28.0f, rowY, GLUT_BITMAP_HELVETICA_12, leftColumn[i]);
        glColor3f(0.92f, 0.94f, 1.0f);
        drawBitmapText2D(x + 140.0f, rowY, GLUT_BITMAP_HELVETICA_12, leftAction[i]);
    }

    for (i = 0; i < 12; ++i) {
        float rowY = y + height - 92.0f - i * 21.0f;
        glColor3f(0.38f, 0.80f, 1.0f);
        drawBitmapText2D(x + 420.0f, rowY, GLUT_BITMAP_HELVETICA_12, rightColumn[i]);
        glColor3f(0.92f, 0.94f, 1.0f);
        drawBitmapText2D(x + 500.0f, rowY, GLUT_BITMAP_HELVETICA_12, rightAction[i]);
    }

    glColor3f(0.62f, 0.72f, 0.88f);
    drawBitmapText2D(x + 24.0f, y + 18.0f,
                     GLUT_BITMAP_HELVETICA_10,
                     "Tip: Press F1 to close this panel and explore the solar system.");
    endOverlay();
}

/* ------------------------------ Camera --------------------------------- */

static Vec3 getCameraTarget(void)
{
    Vec3 target = vec3(targetOffsetX, targetOffsetY, targetOffsetZ);
    if (cameraMode == 1) {
        target = add3(getBodyPosition(selectedBody), target);
    }
    return target;
}

static void applyCamera(void)
{
    Vec3 target = getCameraTarget();
    float yaw = DEG_TO_RAD(cameraYaw);
    float pitch = DEG_TO_RAD(cameraPitch);
    float distance = cameraDistance;
    Vec3 eye;

    if (cameraMode == 2) {
        target = selectedBody == 0 ? vec3(0.0f, 0.0f, 0.0f) : getBodyPosition(selectedBody);
        eye = vec3(target.x, target.y + 43.0f, target.z + 0.01f);
        gluLookAt(eye.x, eye.y, eye.z,
                  target.x, target.y, target.z,
                  0.0f, 0.0f, -1.0f);
        return;
    }

    if (cameraMode == 3) {
        float a = simulationTime * 0.16f;
        target = vec3(0.0f, 0.0f, 0.0f);
        eye = vec3(cosf(a) * 34.0f, 13.0f + sinf(a * 0.65f) * 5.0f,
                   sinf(a) * 34.0f);
        gluLookAt(eye.x, eye.y, eye.z,
                  target.x, target.y, target.z,
                  0.0f, 1.0f, 0.0f);
        return;
    }

    if (cameraMode == 1) {
        float selectedRadius = bodies[selectedBody].visualRadius;
        distance = clampf(cameraDistance * 0.30f,
                          selectedRadius * 4.5f + 2.0f,
                          selectedRadius * 9.0f + 9.0f);
    }

    eye.x = target.x + distance * cosf(pitch) * sinf(yaw);
    eye.y = target.y + distance * sinf(pitch);
    eye.z = target.z + distance * cosf(pitch) * cosf(yaw);

    gluLookAt(eye.x, eye.y, eye.z,
              target.x, target.y, target.z,
              0.0f, 1.0f, 0.0f);
}

static void moveCameraTarget(unsigned char key)
{
    float step = 0.65f;
    float yaw = DEG_TO_RAD(cameraYaw);
    Vec3 forward = normalize3(vec3(-sinf(yaw), 0.0f, -cosf(yaw)));
    Vec3 right = normalize3(cross3(forward, vec3(0.0f, 1.0f, 0.0f)));
    Vec3 move = vec3(0.0f, 0.0f, 0.0f);

    if (cameraMode == 2 || cameraMode == 3) return;

    switch (key) {
        case 'w': move = forward; break;
        case 's': move = scale3(forward, -1.0f); break;
        case 'a': move = scale3(right, -1.0f); break;
        case 'd': move = right; break;
        case 'q': move.y = -1.0f; break;
        case 'e': move.y = 1.0f; break;
        default: return;
    }

    targetOffsetX += move.x * step;
    targetOffsetY += move.y * step;
    targetOffsetZ += move.z * step;
}

/* ------------------------------ Main render ---------------------------- */

static void display(void)
{
    int i;
    GLfloat lightPosition[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat lightDiffuse[]  = {1.0f, 0.87f, 0.68f, 1.0f};
    GLfloat lightAmbient[]  = {0.075f, 0.08f, 0.12f, 1.0f};
    GLfloat lightSpecular[] = {1.0f, 0.92f, 0.78f, 1.0f};

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    applyCamera();

    drawStars();
    drawReferenceGrid();

    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    for (i = 1; i < BODY_COUNT; ++i) {
        drawOrbitPath(i);
    }

    drawAsteroidBelt();
    drawKuiperBelt();
    drawComet();

    for (i = 0; i < BODY_COUNT; ++i) {
        drawBody(i);
    }

    drawMoons();
    drawLabels();
    drawHud();
    drawHelpPanel();

    glutSwapBuffers();
}

/* ------------------------------ Updates -------------------------------- */

static void updateFps(int now)
{
    fpsFrameCount++;
    if (now - fpsLastTime >= 500) {
        fps = fpsFrameCount * 1000.0f / (float)(now - fpsLastTime);
        fpsFrameCount = 0;
        fpsLastTime = now;
    }
}

static void update(void)
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt;

    if (lastFrameTime == 0) lastFrameTime = now;
    dt = (now - lastFrameTime) / 1000.0f;
    lastFrameTime = now;
    dt = clampf(dt, 0.0f, 0.05f);

    if (!paused) {
        simulationTime += dt * simulationSpeed;
        updateCometTrail();
    }

    updateFps(now);
    glutPostRedisplay();
}

static void myTimer(int value)
{
    (void)value;
    update();
    glutTimerFunc(TIMER_MS, myTimer, 0);
}

/* ------------------------------ Input ---------------------------------- */

static void resetScene(void)
{
    simulationTime = 0.0f;
    simulationSpeed = 1.0f;
    paused = 0;
    selectedBody = 3;
    cameraMode = 0;
    cameraYaw = 28.0f;
    cameraPitch = 20.0f;
    cameraDistance = 44.0f;
    targetOffsetX = 0.0f;
    targetOffsetY = 0.0f;
    targetOffsetZ = 0.0f;
    cometTrailHead = 0;
    cometTrailCount = 0;
}

static void toggleFullscreen(void)
{
    if (!fullscreenMode) {
        windowedWidth = glutGet(GLUT_WINDOW_WIDTH);
        windowedHeight = glutGet(GLUT_WINDOW_HEIGHT);
        fullscreenMode = 1;
        glutFullScreen();
    } else {
        fullscreenMode = 0;
        glutReshapeWindow(windowedWidth, windowedHeight);
        glutPositionWindow(windowedX, windowedY);
    }
}

static void keyboardDown(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key >= 'A' && key <= 'Z') key = (unsigned char)(key - 'A' + 'a');
    switch (key) {
        case 27: /* Escape */
            printf("CosmoSim3D closed successfully.\n");
            exit(EXIT_SUCCESS);
            break;
        case ' ':
            paused = !paused;
            break;
        case '+':
        case '=':
            simulationSpeed = clampf(simulationSpeed * 1.35f, 0.05f, 32.0f);
            break;
        case '-':
        case '_':
            simulationSpeed = clampf(simulationSpeed / 1.35f, 0.05f, 32.0f);
            break;
        case 'r':
            resetScene();
            break;
        case 'o':
            showOrbits = !showOrbits;
            break;
        case 'l':
            showLabels = !showLabels;
            break;
        case 'b':
            showAsteroids = !showAsteroids;
            break;
        case 'n':
            showAtmospheres = !showAtmospheres;
            break;
        case 'k':
            showMoonOrbits = !showMoonOrbits;
            break;
        case 'j':
            showStars = !showStars;
            break;
        case 'g':
            showGrid = !showGrid;
            break;
        case 'm':
            showComet = !showComet;
            break;
        case 'h':
            showHud = !showHud;
            break;
        case 'c':
            cameraMode = (cameraMode + 1) % 4;
            break;
        case 'f':
            cameraMode = 1;
            targetOffsetX = targetOffsetY = targetOffsetZ = 0.0f;
            break;
        case 't':
            cameraMode = 2;
            break;
        case 'v':
            cameraMode = 0;
            break;
        case 'p':
            selectedBody = 9;
            break;
        case '0': selectedBody = 0; break;
        case '1': selectedBody = 1; break;
        case '2': selectedBody = 2; break;
        case '3': selectedBody = 3; break;
        case '4': selectedBody = 4; break;
        case '5': selectedBody = 5; break;
        case '6': selectedBody = 6; break;
        case '7': selectedBody = 7; break;
        case '8': selectedBody = 8; break;
        case '9': selectedBody = 9; break;
        case 'w':
        case 'a':
        case 's':
        case 'd':
        case 'q':
        case 'e':
            moveCameraTarget(key);
            break;
        default:
            break;
    }

    glutPostRedisplay();
}

static void specialDown(int key, int x, int y)
{
    (void)x;
    (void)y;
    switch (key) {
        case GLUT_KEY_LEFT:
            selectedBody = (selectedBody - 1 + BODY_COUNT) % BODY_COUNT;
            break;
        case GLUT_KEY_RIGHT:
            selectedBody = (selectedBody + 1) % BODY_COUNT;
            break;
        case GLUT_KEY_F1:
            showHelp = !showHelp;
            break;
        case GLUT_KEY_UP:
            cameraPitch = clampf(cameraPitch + 3.0f, -82.0f, 82.0f);
            break;
        case GLUT_KEY_DOWN:
            cameraPitch = clampf(cameraPitch - 3.0f, -82.0f, 82.0f);
            break;
        case GLUT_KEY_F11:
            toggleFullscreen();
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

static void mouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        mouseLeftDown = (state == GLUT_DOWN);
    } else if (button == GLUT_RIGHT_BUTTON) {
        mouseRightDown = (state == GLUT_DOWN);
    } else if (state == GLUT_DOWN && button == 3) {
        cameraDistance *= 0.90f;
        cameraDistance = clampf(cameraDistance, 4.0f, 95.0f);
        glutPostRedisplay();
    } else if (state == GLUT_DOWN && button == 4) {
        cameraDistance *= 1.10f;
        cameraDistance = clampf(cameraDistance, 4.0f, 95.0f);
        glutPostRedisplay();
    }

    lastMouseX = x;
    lastMouseY = y;
}

static void mouseMotion(int x, int y)
{
    int dx = x - lastMouseX;
    int dy = y - lastMouseY;

    if (mouseLeftDown && cameraMode != 3) {
        cameraMode = (cameraMode == 2) ? 0 : cameraMode;
        cameraYaw += dx * 0.35f;
        cameraPitch -= dy * 0.28f;
        cameraPitch = clampf(cameraPitch, -82.0f, 82.0f);
    }

    if (mouseRightDown && cameraMode != 2 && cameraMode != 3) {
        float scale = cameraDistance * 0.0025f;
        targetOffsetX -= dx * scale;
        targetOffsetY += dy * scale;
    }

    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
}


/* ------------------------------ Window callbacks ----------------------- */

static void reshape(int width, int height)
{
    if (height <= 0) height = 1;
    windowWidth = width;
    windowHeight = height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(48.0, (double)width / (double)height, 0.10, 260.0);
    glMatrixMode(GL_MODELVIEW);
}


/* ------------------------------ Initialization ------------------------- */

static float randomRange(float minimum, float maximum)
{
    return minimum + (maximum - minimum) * ((float)rand() / (float)RAND_MAX);
}

static void initializeStars(void)
{
    int i;
    /* Star spectral type tints: blue-white, white, yellow, orange-red */
    static const float starR[] = {0.78f, 1.00f, 1.00f, 1.00f, 1.00f};
    static const float starG[] = {0.84f, 0.98f, 0.96f, 0.80f, 0.65f};
    static const float starB[] = {1.00f, 1.00f, 0.75f, 0.55f, 0.40f};
    for (i = 0; i < MAX_STARS; ++i) {
        int type;
        float theta = randomRange(0.0f, (float)(2.0 * M_PI));
        float phi = acosf(randomRange(-1.0f, 1.0f));
        float radius = randomRange(82.0f, 130.0f);
        stars[i].x = radius * sinf(phi) * cosf(theta);
        stars[i].y = radius * cosf(phi);
        stars[i].z = radius * sinf(phi) * sinf(theta);
        stars[i].brightness = randomRange(0.40f, 1.0f);
        stars[i].size = randomRange(0.6f, 3.0f);
        /* assign a spectral color with bias toward white/blue-white */
        type = (int)(randomRange(0.0f, 4.99f));
        stars[i].r = starR[type];
        stars[i].g = starG[type];
        stars[i].b = starB[type];
    }
}

static void initializeAsteroids(void)
{
    int i;
    for (i = 0; i < MAX_ASTEROIDS; ++i) {
        asteroids[i].angle = randomRange(0.0f, (float)(2.0 * M_PI));
        asteroids[i].radius = randomRange(10.35f, 11.55f);
        asteroids[i].height = randomRange(-0.42f, 0.42f);
        asteroids[i].size = randomRange(1.0f, 2.5f);
        asteroids[i].shade = randomRange(0.46f, 0.90f);
    }
}

static void initializeKuiperBelt(void)
{
    int i;
    for (i = 0; i < MAX_KUIPER; ++i) {
        kuiperBelt[i].angle  = randomRange(0.0f, (float)(2.0 * M_PI));
        kuiperBelt[i].radius = randomRange(30.5f, 42.0f);
        kuiperBelt[i].height = randomRange(-2.2f, 2.2f);
        kuiperBelt[i].size   = randomRange(0.6f, 1.4f);
        kuiperBelt[i].shade  = randomRange(0.28f, 0.58f);
    }
}

static void init(void)
{
    GLfloat globalAmbient[] = {0.07f, 0.075f, 0.11f, 1.0f};

    srand(2026);
    initializeStars();
    initializeAsteroids();
    initializeKuiperBelt();

    glClearColor(0.002f, 0.003f, 0.014f, 1.0f);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_CULL_FACE);

    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    /* Keep the cursor visible at all times. */
    glutSetCursor(GLUT_CURSOR_INHERIT);

    lastFrameTime = glutGet(GLUT_ELAPSED_TIME);
    fpsLastTime = lastFrameTime;
}

/* ------------------------------ Main ----------------------------------- */

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(70, 45);
    mainWindow = glutCreateWindow("CosmoSim3D - FreeGLUT OpenGL Solar System");
    if (mainWindow <= 0) {
        fprintf(stderr, "Failed to create the FreeGLUT window.\n");
        return EXIT_FAILURE;
    }

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutSpecialFunc(specialDown);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(TIMER_MS, myTimer, 0);

    printf("CosmoSim3D started. Press F1 for controls.\n");
    glutMainLoop();

    return EXIT_SUCCESS;
}
