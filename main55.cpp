#include <GL/glew.h>
#include <GL/glut.h>
#include <FreeImage.h>
#include <stdio.h>

using namespace std;

GLuint texture_Earth_ID;
GLuint texture_Moon_ID;
GLuint textureID = 0;

void createObject(float radius)
{
    GLUquadric* object = gluNewQuadric();
    gluQuadricTexture(object, GL_TRUE);
    gluQuadricNormals(object, GLU_SMOOTH);
    gluSphere(object, radius, 100, 100);
}

float tickEarth = 0.0f;
float tickMoon = 0.0f;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

    glPushMatrix();
    glRotatef(tickEarth += 0.1f, 0.0f, 0.0f, 1.0f);
    glBindTexture(GL_TEXTURE_2D, texture_Earth_ID);
    createObject(5.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(20.0f, 0.0f, 0.0f);   
    glBindTexture(GL_TEXTURE_2D, texture_Moon_ID);
    createObject(2.0f);
    glPopMatrix();

    glPopMatrix();

    glutSwapBuffers();
    glutPostRedisplay();
}

int loadTexture(const char* path)
{
    glGenTextures(1, &textureID);

    int imgWidth, imgHeight;
    void* imgData;
    FREE_IMAGE_FORMAT format = FreeImage_GetFIFFromFilename(path);
    if (format == FIF_UNKNOWN)
    {
        printf("Unknown file type: %s\n", path);
        return -1;
    }

    FIBITMAP* bitmap = FreeImage_Load(format, path, 0);
    if (!bitmap)
    {
        printf("Failed to load texture: %s\n", path);
        return -1;
    }

    FIBITMAP* bitmap2 = FreeImage_ConvertTo24Bits(bitmap);
    FreeImage_Unload(bitmap);

    imgData   = FreeImage_GetBits(bitmap2);
    imgWidth  = FreeImage_GetWidth(bitmap2);
    imgHeight = FreeImage_GetHeight(bitmap2);

    if (imgData)
    {
        glBindTexture(GL_TEXTURE_2D, textureID);

        int formatColor = (FI_RGBA_RED == 0) ? GL_RGB : GL_BGR;

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA,
            imgWidth,
            imgHeight,
            0,
            formatColor,
            GL_UNSIGNED_BYTE,
            imgData
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

        textureID++;
        return textureID - 1;
    }

    return -1;
}

void initProjection()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POLYGON_SMOOTH);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1800.0 / 900.0, 1.0, 100.0);
    gluLookAt(25.0, 25.0, 25.0, 0.0,  0.0,  0.0, 0.0,  1.0,  0.0);
    glMatrixMode(GL_MODELVIEW);
    texture_Earth_ID = loadTexture("textures/bumi.png");
    texture_Moon_ID  = loadTexture("textures/bulan.jpg");
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glewInit();

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("2406115_Aldhiaz TresnaLugina A"); //

    initProjection();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
