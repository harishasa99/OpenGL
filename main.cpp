#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef CLAMP
#define CLAMP(x,a,b) ((x)<(a)?(a):((x)>(b)?(b):(x)))
#endif

GLuint texGrass = 0;
GLuint texWater = 0;
GLuint texWall  = 0;
GLuint texRoof  = 0;
GLuint texWood  = 0;
GLuint texSky   = 0;
GLuint texLeaves = 0;

float cloudMove = 0.0f;
float boatMove = -18.0f;
float boatSpeed = 0.05f;

float camYaw = 20.0f;
float camPitch = 18.0f;
float camDist = 38.0f;

int lastMouseX = 0;
int lastMouseY = 0;
int leftButtonDown = 0;

void NormalFrom3Pts(double ax, double ay, double az,
                    double bx, double by, double bz,
                    double cx, double cy, double cz)
{
    double ux = bx - ax, uy = by - ay, uz = bz - az;
    double vx = cx - ax, vy = cy - ay, vz = cz - az;
    double nx = uy * vz - uz * vy;
    double ny = uz * vx - ux * vz;
    double nz = ux * vy - uy * vx;
    double len = sqrt(nx * nx + ny * ny + nz * nz);
    if (len < 1e-12) return;
    glNormal3d(nx / len, ny / len, nz / len);
}

void DrawBox(double a, double c, double b)
{
    double ax = a * 0.5, cy = c * 0.5, bz = b * 0.5;

    glBegin(GL_QUADS);

    glNormal3f(0.f, 0.f, 1.f);
    glVertex3d(-ax, -cy, +bz);
    glVertex3d(+ax, -cy, +bz);
    glVertex3d(+ax, +cy, +bz);
    glVertex3d(-ax, +cy, +bz);

    glNormal3f(0.f, 0.f, -1.f);
    glVertex3d(+ax, -cy, -bz);
    glVertex3d(-ax, -cy, -bz);
    glVertex3d(-ax, +cy, -bz);
    glVertex3d(+ax, +cy, -bz);

    glNormal3f(-1.f, 0.f, 0.f);
    glVertex3d(-ax, -cy, -bz);
    glVertex3d(-ax, -cy, +bz);
    glVertex3d(-ax, +cy, +bz);
    glVertex3d(-ax, +cy, -bz);

    glNormal3f(1.f, 0.f, 0.f);
    glVertex3d(+ax, -cy, +bz);
    glVertex3d(+ax, -cy, -bz);
    glVertex3d(+ax, +cy, -bz);
    glVertex3d(+ax, +cy, +bz);

    glNormal3f(0.f, 1.f, 0.f);
    glVertex3d(-ax, +cy, +bz);
    glVertex3d(+ax, +cy, +bz);
    glVertex3d(+ax, +cy, -bz);
    glVertex3d(-ax, +cy, -bz);

    glNormal3f(0.f, -1.f, 0.f);
    glVertex3d(-ax, -cy, -bz);
    glVertex3d(+ax, -cy, -bz);
    glVertex3d(+ax, -cy, +bz);
    glVertex3d(-ax, -cy, +bz);

    glEnd();
}

void DrawBoxTextured(double a, double c, double b, float uRepeat, float vRepeat)
{
    double ax = a * 0.5, cy = c * 0.5, bz = b * 0.5;

    glBegin(GL_QUADS);

    glNormal3f(0.f, 0.f, 1.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(-ax, -cy, +bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(+ax, -cy, +bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(+ax, +cy, +bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(-ax, +cy, +bz);

    glNormal3f(0.f, 0.f, -1.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(+ax, -cy, -bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(-ax, -cy, -bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(-ax, +cy, -bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(+ax, +cy, -bz);

    glNormal3f(-1.f, 0.f, 0.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(-ax, -cy, -bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(-ax, -cy, +bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(-ax, +cy, +bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(-ax, +cy, -bz);

    glNormal3f(1.f, 0.f, 0.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(+ax, -cy, +bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(+ax, -cy, -bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(+ax, +cy, -bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(+ax, +cy, +bz);

    glNormal3f(0.f, 1.f, 0.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(-ax, +cy, +bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(+ax, +cy, +bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(+ax, +cy, -bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(-ax, +cy, -bz);

    glNormal3f(0.f, -1.f, 0.f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3d(-ax, -cy, -bz);
    glTexCoord2f(uRepeat, 0.0f);    glVertex3d(+ax, -cy, -bz);
    glTexCoord2f(uRepeat, vRepeat); glVertex3d(+ax, -cy, +bz);
    glTexCoord2f(0.0f, vRepeat);    glVertex3d(-ax, -cy, +bz);

    glEnd();
}

void CreateTexture(GLuint* tex, unsigned char* data, int W, int H)
{
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, *tex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, W, H, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void CreateGrassTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            int i = (y * W + x) * 3;
            int n = rand() % 40;
            data[i + 0] = (unsigned char)CLAMP(20 + n / 4, 0, 255);
            data[i + 1] = (unsigned char)CLAMP(120 + n, 0, 255);
            data[i + 2] = (unsigned char)CLAMP(20 + n / 5, 0, 255);

            if ((x + y) % 17 == 0)
            {
                data[i + 0] = 35;
                data[i + 1] = 160;
                data[i + 2] = 35;
            }
        }
    }

    CreateTexture(&texGrass, data, W, H);
}

void CreateWaterTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            float fx = (float)x / W;
            float fy = (float)y / H;
            float wave = 0.5f + 0.5f * sinf(fx * 20.0f + fy * 12.0f);

            int i = (y * W + x) * 3;
            data[i + 0] = (unsigned char)(20 + 20 * wave);
            data[i + 1] = (unsigned char)(90 + 50 * wave);
            data[i + 2] = (unsigned char)(170 + 60 * wave);
        }
    }

    CreateTexture(&texWater, data, W, H);
}

void CreateWallTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            int i = (y * W + x) * 3;
            int brick = ((x / 16) + (y / 16)) % 2;
            int base = brick ? 195 : 210;
            int n = rand() % 12 - 6;

            data[i + 0] = (unsigned char)CLAMP(base + n + 20, 0, 255);
            data[i + 1] = (unsigned char)CLAMP(base + n + 5, 0, 255);
            data[i + 2] = (unsigned char)CLAMP(base + n - 10, 0, 255);

            if (x % 16 == 0 || y % 16 == 0)
            {
                data[i + 0] = 120;
                data[i + 1] = 95;
                data[i + 2] = 75;
            }
        }
    }

    CreateTexture(&texWall, data, W, H);
}

void CreateRoofTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            int i = (y * W + x) * 3;
            int stripe = ((x / 10) % 2);
            data[i + 0] = stripe ? 125 : 145;
            data[i + 1] = stripe ? 35  : 45;
            data[i + 2] = stripe ? 35  : 40;

            if (y % 18 == 0)
            {
                data[i + 0] = 90;
                data[i + 1] = 20;
                data[i + 2] = 20;
            }
        }
    }

    CreateTexture(&texRoof, data, W, H);
}

void CreateWoodTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            float u = (float)x / W;
            float v = (float)y / H;
            float grain = 0.5f + 0.5f * sinf(18.0f * u + 5.0f * sinf(3.0f * v));

            int i = (y * W + x) * 3;
            data[i + 0] = (unsigned char)(90 + 70 * grain);
            data[i + 1] = (unsigned char)(55 + 45 * grain);
            data[i + 2] = (unsigned char)(20 + 25 * grain);
        }
    }

    CreateTexture(&texWood, data, W, H);
}

void CreateSkyTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            float t = (float)y / (H - 1);
            int i = (y * W + x) * 3;

            data[i + 0] = (unsigned char)(80 + 70 * (1.0f - t));
            data[i + 1] = (unsigned char)(140 + 70 * (1.0f - t));
            data[i + 2] = (unsigned char)(220 + 25 * (1.0f - t));
        }
    }

    CreateTexture(&texSky, data, W, H);
}

void CreateLeavesTexture()
{
    const int W = 128, H = 128;
    unsigned char data[W * H * 3];

    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            int i = (y * W + x) * 3;

            int n = rand() % 50;
            data[i + 0] = (unsigned char)CLAMP(20 + n / 3, 0, 255);
            data[i + 1] = (unsigned char)CLAMP(100 + n, 0, 255);
            data[i + 2] = (unsigned char)CLAMP(20 + n / 4, 0, 255);

            if ((x / 8 + y / 8) % 2 == 0)
            {
                data[i + 0] = (unsigned char)CLAMP(data[i + 0] + 10, 0, 255);
                data[i + 1] = (unsigned char)CLAMP(data[i + 1] + 20, 0, 255);
                data[i + 2] = (unsigned char)CLAMP(data[i + 2] + 5, 0, 255);
            }
        }
    }

    CreateTexture(&texLeaves, data, W, H);
}

void DrawTree(float x, float z, float scale)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glScalef(scale, scale, scale);

    // stablo
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWood);
    glColor3f(1,1,1);

    glPushMatrix();
    glTranslatef(0.0f, 1.4f, 0.0f);
    DrawBoxTextured(0.7, 2.8, 0.7, 1.0f, 2.0f);
    glPopMatrix();

    // krošnja - centralni deo
    glBindTexture(GL_TEXTURE_2D, texLeaves);

    glPushMatrix();
    glTranslatef(0.0f, 3.6f, 0.0f);
    DrawBoxTextured(2.4, 2.0, 2.4, 1.0f, 1.0f);
    glPopMatrix();

    // levi deo krošnje
    glPushMatrix();
    glTranslatef(-1.0f, 3.2f, 0.0f);
    DrawBoxTextured(1.8, 1.6, 1.8, 1.0f, 1.0f);
    glPopMatrix();

    // desni deo krošnje
    glPushMatrix();
    glTranslatef(1.0f, 3.2f, 0.0f);
    DrawBoxTextured(1.8, 1.6, 1.8, 1.0f, 1.0f);
    glPopMatrix();

    // gornji deo krošnje
    glPushMatrix();
    glTranslatef(0.0f, 4.7f, 0.0f);
    DrawBoxTextured(1.6, 1.4, 1.6, 1.0f, 1.0f);
    glPopMatrix();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}
void DrawGround()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texGrass);
    glColor3f(1,1,1);

    glNormal3f(0,1,0);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0);   glVertex3f(-25, 0, -20);
    glTexCoord2f(12,0);  glVertex3f( 25, 0, -20);
    glTexCoord2f(12,10); glVertex3f( 25, 0,  20);
    glTexCoord2f(0,10);  glVertex3f(-25, 0,  20);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void DrawRiver()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWater);
    glColor3f(1,1,1);

    glNormal3f(0,1,0);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0);  glVertex3f(-25, 0.02f, -3);
    glTexCoord2f(8,0);  glVertex3f( 25, 0.02f, -3);
    glTexCoord2f(8,2);  glVertex3f( 25, 0.02f,  3);
    glTexCoord2f(0,2);  glVertex3f(-25, 0.02f,  3);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void DrawSkyPlane()
{
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSky);
    glColor3f(1,1,1);

    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex3f(-25, 0, -19.5f);
    glTexCoord2f(1,0); glVertex3f( 25, 0, -19.5f);
    glTexCoord2f(1,1); glVertex3f( 25, 18, -19.5f);
    glTexCoord2f(0,1); glVertex3f(-25, 18, -19.5f);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

void DrawSun()
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(14.0f, 13.5f, -18.8f);
    glColor3f(1.0f, 0.9f, 0.2f);
    glutSolidSphere(1.2, 30, 30);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void DrawCloud(float x, float y, float z)
{
    glDisable(GL_LIGHTING);
    glColor3f(1,1,1);

    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(0.8, 20, 20);

    glPushMatrix(); glTranslatef(0.8f, 0.2f, 0); glutSolidSphere(0.7, 20, 20); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.8f, 0.15f, 0); glutSolidSphere(0.65, 20, 20); glPopMatrix();
    glPushMatrix(); glTranslatef(0.2f, 0.45f, 0); glutSolidSphere(0.75, 20, 20); glPopMatrix();

    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void DrawHouse()
{
    glPushMatrix();
    glTranslatef(-8.0f, 2.0f, -8.0f);

    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, texWall);
    glColor3f(1,1,1);
    DrawBoxTextured(7.0, 4.0, 5.0, 3.0f, 2.0f);

    glBindTexture(GL_TEXTURE_2D, texRoof);
    glBegin(GL_TRIANGLES);

    NormalFrom3Pts(-3.9, 2.0,  2.7,  3.9, 2.0,  2.7, 0.0, 4.3,  2.7);
    glTexCoord2f(0,0); glVertex3f(-3.9f, 2.0f,  2.7f);
    glTexCoord2f(1,0); glVertex3f( 3.9f, 2.0f,  2.7f);
    glTexCoord2f(0.5f,1); glVertex3f(0.0f, 4.3f,  2.7f);

    NormalFrom3Pts(-3.9, 2.0, -2.7, 0.0, 4.3, -2.7, 3.9, 2.0, -2.7);
    glTexCoord2f(0,0); glVertex3f(-3.9f, 2.0f, -2.7f);
    glTexCoord2f(0.5f,1); glVertex3f(0.0f, 4.3f, -2.7f);
    glTexCoord2f(1,0); glVertex3f( 3.9f, 2.0f, -2.7f);

    glEnd();

    glBegin(GL_QUADS);

    NormalFrom3Pts(-3.9, 2.0, -2.7, -3.9, 2.0, 2.7, 0.0, 4.3, 2.7);
    glTexCoord2f(0,0); glVertex3f(-3.9f, 2.0f, -2.7f);
    glTexCoord2f(1,0); glVertex3f(-3.9f, 2.0f,  2.7f);
    glTexCoord2f(1,1); glVertex3f( 0.0f, 4.3f,  2.7f);
    glTexCoord2f(0,1); glVertex3f( 0.0f, 4.3f, -2.7f);

    NormalFrom3Pts(3.9, 2.0, 2.7, 3.9, 2.0, -2.7, 0.0, 4.3, -2.7);
    glTexCoord2f(0,0); glVertex3f(3.9f, 2.0f,  2.7f);
    glTexCoord2f(1,0); glVertex3f(3.9f, 2.0f, -2.7f);
    glTexCoord2f(1,1); glVertex3f(0.0f, 4.3f, -2.7f);
    glTexCoord2f(0,1); glVertex3f(0.0f, 4.3f,  2.7f);

    glEnd();

    glDisable(GL_TEXTURE_2D);

    glColor3f(0.35f, 0.2f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, 2.56f);
    DrawBox(1.2, 2.2, 0.15);
    glPopMatrix();

    glColor3f(0.4f, 0.7f, 1.0f);
    glPushMatrix();
    glTranslatef(-1.8f, 0.6f, 2.56f);
    DrawBox(1.0, 0.9, 0.1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.8f, 0.6f, 2.56f);
    DrawBox(1.0, 0.9, 0.1);
    glPopMatrix();

    glPopMatrix();
}

void DrawSmallHouse(float x, float z, float scale)
{
    glPushMatrix();
    glTranslatef(x, 1.2f * scale, z);
    glScalef(scale, scale, scale);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWall);
    glColor3f(1,1,1);
    DrawBoxTextured(3.0, 2.4, 2.5, 2.0f, 1.5f);

    glBindTexture(GL_TEXTURE_2D, texRoof);
    glBegin(GL_TRIANGLES);

    NormalFrom3Pts(-1.8, 1.2,  1.35, 1.8, 1.2,  1.35, 0.0, 2.5, 1.35);
    glTexCoord2f(0,0); glVertex3f(-1.8f, 1.2f,  1.35f);
    glTexCoord2f(1,0); glVertex3f( 1.8f, 1.2f,  1.35f);
    glTexCoord2f(0.5f,1); glVertex3f(0.0f, 2.5f,  1.35f);

    NormalFrom3Pts(-1.8, 1.2, -1.35, 0.0, 2.5, -1.35, 1.8, 1.2, -1.35);
    glTexCoord2f(0,0); glVertex3f(-1.8f, 1.2f, -1.35f);
    glTexCoord2f(0.5f,1); glVertex3f(0.0f, 2.5f, -1.35f);
    glTexCoord2f(1,0); glVertex3f( 1.8f, 1.2f, -1.35f);

    glEnd();

    glBegin(GL_QUADS);

    NormalFrom3Pts(-1.8, 1.2, -1.35, -1.8, 1.2, 1.35, 0.0, 2.5, 1.35);
    glTexCoord2f(0,0); glVertex3f(-1.8f, 1.2f, -1.35f);
    glTexCoord2f(1,0); glVertex3f(-1.8f, 1.2f,  1.35f);
    glTexCoord2f(1,1); glVertex3f( 0.0f, 2.5f,  1.35f);
    glTexCoord2f(0,1); glVertex3f( 0.0f, 2.5f, -1.35f);

    NormalFrom3Pts(1.8, 1.2, 1.35, 1.8, 1.2, -1.35, 0.0, 2.5, -1.35);
    glTexCoord2f(0,0); glVertex3f(1.8f, 1.2f,  1.35f);
    glTexCoord2f(1,0); glVertex3f(1.8f, 1.2f, -1.35f);
    glTexCoord2f(1,1); glVertex3f(0.0f, 2.5f, -1.35f);
    glTexCoord2f(0,1); glVertex3f(0.0f, 2.5f,  1.35f);

    glEnd();
    glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}

void DrawBoat()
{
    glPushMatrix();
    glTranslatef(boatMove, 0.45f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWood);
    glColor3f(1,1,1);

    glBegin(GL_QUADS);

    glNormal3f(0,1,0);
    glTexCoord2f(0,0); glVertex3f(-1.8f, 0.2f, -0.7f);
    glTexCoord2f(1,0); glVertex3f( 1.8f, 0.2f, -0.7f);
    glTexCoord2f(1,1); glVertex3f( 1.2f, 0.2f,  0.7f);
    glTexCoord2f(0,1); glVertex3f(-1.2f, 0.2f,  0.7f);

    glNormal3f(0,-1,0);
    glTexCoord2f(0,0); glVertex3f(-1.5f, -0.2f, -0.5f);
    glTexCoord2f(1,0); glVertex3f( 1.5f, -0.2f, -0.5f);
    glTexCoord2f(1,1); glVertex3f( 1.0f, -0.2f,  0.5f);
    glTexCoord2f(0,1); glVertex3f(-1.0f, -0.2f,  0.5f);

    glEnd();

    glBegin(GL_TRIANGLES);
    NormalFrom3Pts(1.8, 0.2, -0.7, 1.5, -0.2, -0.5, 1.2, 0.2, 0.7);
    glTexCoord2f(0,0); glVertex3f(1.8f, 0.2f, -0.7f);
    glTexCoord2f(1,0); glVertex3f(1.5f, -0.2f, -0.5f);
    glTexCoord2f(0.5f,1); glVertex3f(1.2f, 0.2f, 0.7f);

    NormalFrom3Pts(-1.8, 0.2, -0.7, -1.2, 0.2, 0.7, -1.5, -0.2, -0.5);
    glTexCoord2f(0,0); glVertex3f(-1.8f, 0.2f, -0.7f);
    glTexCoord2f(1,0); glVertex3f(-1.2f, 0.2f, 0.7f);
    glTexCoord2f(0.5f,1); glVertex3f(-1.5f, -0.2f, -0.5f);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.45f, 0.25f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    DrawBox(0.08, 1.6, 0.08);
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glColor3f(0.95f, 0.95f, 0.92f);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.05f, 1.5f, 0.0f);
    glVertex3f(0.05f, 0.3f, 0.0f);
    glVertex3f(1.2f, 0.9f, 0.0f);
    glEnd();
    glEnable(GL_LIGHTING);

    glPopMatrix();
}
void DrawFenceBehindHouses()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWood);
    glColor3f(1,1,1);

    // stubovi pozadi iza kucica
    for (float x = -14.0f; x <= 14.0f; x += 1.6f)
    {
        glPushMatrix();
        glTranslatef(x, 1.0f, -12.0f);
        DrawBoxTextured(0.18, 2.0, 0.18, 1, 1);
        glPopMatrix();
    }

    // dve horizontalne letve
    glPushMatrix();
    glTranslatef(0.0f, 1.6f, -12.0f);
    DrawBoxTextured(28.0, 0.15, 0.12, 10, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.9f, -12.0f);
    DrawBoxTextured(28.0, 0.15, 0.12, 10, 1);
    glPopMatrix();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void SetupLights()
{
    GLfloat lightPos[] = { 12.0f, 10.0f, 8.0f, 1.0f };
    GLfloat amb[]      = { 0.35f, 0.35f, 0.35f, 1.0f };
    GLfloat diff[]     = { 0.95f, 0.95f, 0.95f, 1.0f };
    GLfloat spec[]     = { 1.0f, 1.0f, 1.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);
}

void SetCamera()
{
    float yawRad = camYaw * (float)M_PI / 180.0f;
    float pitchRad = camPitch * (float)M_PI / 180.0f;

    float eyeX = camDist * cosf(pitchRad) * sinf(yawRad);
    float eyeY = camDist * sinf(pitchRad);
    float eyeZ = camDist * cosf(pitchRad) * cosf(yawRad);

    gluLookAt(eyeX, eyeY, eyeZ,
              0.0f, 3.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    SetCamera();
    SetupLights();

    DrawSkyPlane();
    DrawSun();

    DrawCloud(-10.0f + cloudMove, 13.0f, -18.5f);
    DrawCloud(-2.0f + cloudMove, 11.8f, -18.4f);
    DrawCloud(7.0f + cloudMove, 12.7f, -18.6f);

    DrawGround();
    DrawRiver();

    DrawHouse();
    DrawSmallHouse(7.5f, -9.0f, 1.1f);
    DrawFenceBehindHouses();

    DrawTree(-15.0f, -6.0f, 1.2f);
    DrawTree(13.0f, -7.0f, 1.0f);

    DrawBoat();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / (double)h, 1.0, 200.0);

    glMatrixMode(GL_MODELVIEW);
}

void timer(int value)
{
    cloudMove += 0.03f;

    // granica da oblaci ne izlaze iz neba
    if (cloudMove > 12.0f)
        cloudMove = -12.0f;

    boatMove += boatSpeed;

    if (boatMove > 20.0f || boatMove < -20.0f)
        boatSpeed = -boatSpeed;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        leftButtonDown = (state == GLUT_DOWN);
        lastMouseX = x;
        lastMouseY = y;
    }

    if (button == 3 && state == GLUT_DOWN)
    {
        camDist -= 1.0f;
        if (camDist < 10.0f) camDist = 10.0f;
        glutPostRedisplay();
    }

    if (button == 4 && state == GLUT_DOWN)
    {
        camDist += 1.0f;
        if (camDist > 90.0f) camDist = 90.0f;
        glutPostRedisplay();
    }
}

void motion(int x, int y)
{
    if (!leftButtonDown) return;

    int dx = x - lastMouseX;
    int dy = y - lastMouseY;

    camYaw += dx * 0.4f;
    camPitch += dy * 0.3f;

    if (camPitch > 80.0f) camPitch = 80.0f;
    if (camPitch < -10.0f) camPitch = -10.0f;

    lastMouseX = x;
    lastMouseY = y;

    glutPostRedisplay();
}

void init()
{
    srand(1);

    glClearColor(0.65f, 0.85f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    GLfloat mat_spec[] = {0.25f, 0.25f, 0.25f, 1.0f};
    GLfloat mat_shin[] = {20.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shin);

    CreateGrassTexture();
    CreateWaterTexture();
    CreateWallTexture();
    CreateRoofTexture();
    CreateWoodTexture();
    CreateSkyTexture();
    CreateLeavesTexture();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1200, 700);
    glutCreateWindow("Kucica na selu pored reke");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
