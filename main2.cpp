#include <GL/glut.h>

float rotationAngle = 0.0;
bool hidden = false;

void myKeyboard(unsigned char key, int x, int y);
void init3DProjection();
void window();
void hiddenCarte();

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GL_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(720, 720);
	glutInitWindowPosition(200, 0);
	init3DProjection();
	glutKeyboardFunc(myKeyboard);
	glutMainLoop();
	return 0;
}

void init3DProjection()
{
	glutCreateWindow("Wire Tetrahedron - 3D Rotation");
	glutDisplayFunc(window);
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-3.0, 3.0, -3.0, 3.0, -5.0, 5.0);
	glMatrixMode(GL_MODELVIEW);
	glShadeModel(GL_FLAT);
	glEnable(GL_DEPTH_TEST);
	glRotatef(15.0, 0, 1, 1);
}

void Cartecius()
{
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_LINES);
	// X line (merah)
	glColor3f(1.0, 0.0, 0.0);
	glVertex3f(-50.0, 0.0, 0.0);
	glVertex3f(50.0, 0.0, 0.0);

	// Y line (hijau)
	glColor3f(0.0, 1.0, 0.0);
	glVertex3f(0.0, -50.0, 0.0);
	glVertex3f(0.0, 50.0, 0.0);

	// Z line (biru)
	glColor3f(0.0, 0.0, 1.0);
	glVertex3f(0.0, 0.0, -50.0);
	glVertex3f(0.0, 0.0, 50.0);
	glEnd();
}

void window()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glPushMatrix();

	glRotatef(rotationAngle, 0, 1, 1);
	hiddenCarte();

	// Warna kuning oranye untuk wire
	glColor3ub(255, 150, 0);
	glutWireTetrahedron();

	glPopMatrix();
	glutSwapBuffers();
	glutPostRedisplay();

	rotationAngle += 0.5; // perputaran lebih cepat sedikit biar kelihatan
}

void myKeyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'c':
		hidden = !hidden;
		break;
	}
	glutPostRedisplay();
}

void hiddenCarte()
{
	if (hidden)
	{
		Cartecius();
	}
}
