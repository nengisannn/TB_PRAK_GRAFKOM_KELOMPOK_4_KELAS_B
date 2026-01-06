#include <Math.h>
#include <GL/glut.h>
void myinit()
{
	glClearColor(1.0, 1.0, 1.0, 1.0f);
	glColor3f(1.0, 0.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-1.0, 10.0, -2.0, 2.0);
	glMatrixMode(GL_MODELVIEW);
}
void display (void)
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3ub(30, 32, 30);
	float x = 0.0;
	glPointSize(1.5);
//	glBegin(GL_LINES);
//	glBegin(GL_LINE_STRIP);
	glBegin(GL_LINE_LOOP);
	for (x = 0.0; x <= 6.28; x += 0.1)
	{ glVertex2f (x, sin (x));
	}
	glEnd();
	glBegin(GL_LINES);
	glColor3ub(60, 61, 55);
	glVertex3f(-10.0, 0.0, 0.0f);
	glVertex3f(10.0, 0.0, 0.0f);
	glVertex3f(0.0, -10.0, 0.0f);
	glVertex3f(0.0, 10.0, 0.0f);
	glEnd();
	
	glFlush();
	
}
void kunci (unsigned char key,int x, int y)
{
	switch (key)
	{
		/* aplikasi behenti ketika tombol q ditekan */
		case 27:
			case 'q':
				exit (0);
				break;
	}
	glutPostRedisplay();
	
}int main (int argc, char *argv [])
{
	
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(400, 400);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("2406179_Neng_Isan_lopiani");
	glutDisplayFunc(display);
	myinit();
	glutMainLoop();
	return 0;
}


