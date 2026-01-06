#include <GL/glut.h>

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	
	//kurfa polynomial derajat 2
	glColor3ub(30, 32, 30); //warnanya max 225
	glPointSize(1.5);
	
	glBegin(GL_POINTS);
	for (float x = -1.5f; x <= 1.5f; x += 0.01f)
	{
		float y = 0.8 * (x * x);
		glVertex2f(x, y - 0.5);
	}
	glEnd();
	
	//Kartesius
	glColor3ub(60, 61, 55);
	glBegin(GL_LINES);
	glVertex2f(-2.0f, 0.0f);
	glVertex2f(2.0f, 0.0f);
	glVertex2f(0.0f, -2.0f);
	glVertex2f(0.0f, 2.0f);
	glEnd();
	
	glFlush();
	
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Code 1 - Polynomial derajat 2");
	glutDisplayFunc(display);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
	glutMainLoop();
	return 0;
}
