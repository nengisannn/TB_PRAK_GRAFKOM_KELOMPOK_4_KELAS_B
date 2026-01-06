#include<GL/glut.h>

void init(const char *title);
void display();

int main(int argc, char **argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(400,400);
	glutInitWindowPosition(100,100);
	init("2406179_Neng_Isan_Lopiani");
	glutMainLoop();
	return 0;
}

void myKeyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'r':
		glutPostRedisplay();
		break;
	}
}

void init(const char*title)
{
	glutCreateWindow(title);
	glutDisplayFunc(display);
	glutKeyboardFunc(myKeyboard);
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-50.0,50.0,-50.0,50.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(1.0,1.0,1.0,1.0);
	glColor3f(0.0,0.0,0.1);
}

void makeSegitiga()
{
	glBegin(GL_TRIANGLES);        // Mulai menggambar segitiga
    	glVertex2i(0, 0);         // Titik pertama
    	glVertex2i(10, 0);        // Titik kedua
    	glVertex2i(5, 10);        // Titik ketiga
	glEnd();
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0,0.0,0.5);
	glRotatef(15.0,0,0,1.0);
	makeSegitiga();
	glFlush();
}

