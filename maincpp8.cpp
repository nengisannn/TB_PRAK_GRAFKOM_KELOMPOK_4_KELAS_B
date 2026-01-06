#include <GL/glew.h>
#include <GL/glut.h>
#include <FreeImage.h>
#include <stdio.h>
#include <cmath>
using namespace std;

GLuint texture_Earth_ID;
GLuint texture_bulan_ID; // Diaktifkan
float moon_distance = 10.0; // Jarak visual Bulan dari pusat koordinat
// Kecepatan rotasi
float earth_rotation_speed = 0.5;
float moon_rotation_speed = 1.0;
// Sudut rotasi
float earth_tick = 0.0;
float moon_tick = 0.0;
void createTexturedSphere(float radius, GLuint textureID) {
GLUquadric* object = gluNewQuadric();
gluQuadricTexture(object, GL_TRUE);
gluQuadricNormals(object, GLU_SMOOTH);
// Bind texture ke object
glBindTexture(GL_TEXTURE_2D, textureID);
// Gambar bola
gluSphere(object, radius, 100, 100);
gluDeleteQuadric(object); // Bersihkan quadric object setelah selesai
}
// --- Render Scene ---
void display() {
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
// --- Rotasi dan Render BUMI ---
glPushMatrix();
// Rotasi Bumi pada sumbu Y (menggantikan sumbu Z pada kode asli)
glRotatef(earth_tick, 0.0, 1.0, 0.0);
// Render Bumi (radius 5)
createTexturedSphere(5.0, texture_Earth_ID);
glPopMatrix();
// --- Rotasi dan Render BULAN ---

glPushMatrix();
// Translasi bulan ke posisi orbit
glTranslatef(moon_distance, 0.0, 0.0);
// Rotasi Bulan pada sumbu Y-nya sendiri (rotasi diri)
glRotatef(moon_tick, 0.0, 1.0, 0.0);
// Render Bulan (radius lebih kecil, misal 1.5)
createTexturedSphere(1.5, texture_bulan_ID);
glPopMatrix();
glutSwapBuffers();
glutPostRedisplay();
// Update sudut rotasi untuk animasi
earth_tick += earth_rotation_speed;
moon_tick += moon_rotation_speed;
// Pastikan sudut tidak terlalu besar
if (earth_tick > 360.0) earth_tick -= 360.0;
if (moon_tick > 360.0) moon_tick -= 360.0;
}
GLuint textureID = 0;
int loadTexture(const char* path) {
glGenTextures(1, &textureID);
void* imgData;
int imgWidth, imgHeight;
FREE_IMAGE_FORMAT format = FreeImage_GetFIFFromFilename(path);
if (format == FIF_UNKNOWN) {
printf("Unknown file type for texture image file %s\n", path);
return -1;
}
FIBITMAP* bitmap = FreeImage_Load(format, path, 0);
if (!bitmap) {
printf("Failed to load image %s\n", path);
return -1;
}
FIBITMAP* bitmap2 = FreeImage_ConvertTo24Bits(bitmap);
FreeImage_Unload(bitmap);
imgData = FreeImage_GetBits(bitmap2);
imgWidth = FreeImage_GetWidth(bitmap2);
imgHeight = FreeImage_GetHeight(bitmap2);
if (imgData) {
printf("Texture image loaded from file %s, size %dx%d\n",
path, imgWidth, imgHeight);
int formatColor = (FI_RGBA_RED == 0) ? GL_RGB : GL_BGR;
glBindTexture(GL_TEXTURE_2D, textureID);
glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgWidth, imgHeight, 0,
formatColor, GL_UNSIGNED_BYTE, imgData);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

return textureID;
}
else {
printf("Failed to get texture data from %s\n", path);
}
return -1;
}
void initProjection() {
glEnable(GL_DEPTH_TEST);
glEnable(GL_POLYGON_SMOOTH);
glShadeModel(GL_SMOOTH);
glEnable(GL_TEXTURE_2D);
glMatrixMode(GL_PROJECTION);
glLoadIdentity();
gluPerspective(45.0, 1800.0 / 900.0, 1.0, 100.0);
gluLookAt(15.0, 10.0, 15.0,
0.0, 0.0, 0.0,
0.0, 1.0, 0.0);
glMatrixMode(GL_MODELVIEW);
texture_Earth_ID = loadTexture("textures/bumi.png");
texture_bulan_ID = loadTexture("textures/bulan.jpg");

if (texture_Earth_ID == -1 || texture_bulan_ID == -1) {
printf("Gagal memuat salah satu atau kedua tekstur!\n");
}
}
int main(int argc, char** argv) {
glutInit(&argc, argv);
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
glutInitWindowSize(1800, 900);
glutInitWindowPosition(100, -50);
glutCreateWindow("2406179 Neng Isan Lopiani");

GLenum err = glewInit();
if (GLEW_OK != err) {
fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
return 1;
}
initProjection();
glutDisplayFunc(display);
glutMainLoop();
return 0;
}
