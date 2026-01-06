#include<GL/glut.h>

//Variable ini digunakan untuk proses scale
float xPos = 1.0;
float yPos = 1.0;

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0,0.0,0.5);
	//kode utama dari translasi X,Y,Z, setiap loop dari display akan diubah oleh xPos dan yPos
	glLoadIdentity();
	glScalef(xPos,yPos,1.0);
	glBegin(GL_TRIANGLES);        // Mulai menggambar segitiga
    	glVertex2i(0, 0);         // Titik pertama
    	glVertex2i(10, 0);        // Titik kedua
    	glVertex2i(5, 10);        // Titik ketiga
	glEnd();
	glFlush();
}

void myKeyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
		case 'a':
			xPos += 1.0;
			break;
		case 'd':
			xPos -= 1.0;
			break;
			
		case 's':
			yPos += 1.0;
			break;
		case 'w':
			yPos -= 1.0;
			break;
	}
	glutPostRedisplay();
}

//const char* SAMA dengan tipe data string
void init()
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-50.0,50.0,-50.0,50.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(1.0,1.0,1.0,1.0);
	glColor3f(0.0,0.0,0.0);
}

int main(int argc, char **argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(400,400);
	glutInitWindowPosition(100,100);
	glutCreateWindow("2406179_Neng_isan_Lopiani");
	glutDisplayFunc(display);
	glutKeyboardFunc(myKeyboard);
	init();
	glutMainLoop();
	return 0;
}

