#include<GL/glut.h>

//variable ini digunakan untuk proses translasi
float xPos = 0.0;
float yPos = 0.0;

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0,0.0,0.5);
	
	//Reset model-view matrix setiap frame
	glLoadIdentity();
	
	//Translasi berdasarkan input keyboard
	glTranslated(xPos, yPos,0);
	
	//Gambar kubus setelah translasi
	glBegin(GL_TRIANGLES);        // Mulai menggambar segitiga
    	glVertex2i(0, 0);         // Titik pertama
    	glVertex2i(10, 0);        // Titik kedua
    	glVertex2i(5, 10);        // Titik ketiga
	glEnd();                      // Selesai menggambar segitiga
	glFlush();
}

void myKeyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
		case 'a':
			xPos -= 1.0;
			break;
		case 'd':
			xPos += 1.0;
			break;
		case 's':
			yPos -= 1.0;
			break;
		case 'w':
			yPos += 1.0;
			break;	
	}
	glutPostRedisplay();
}

//const char* SMA dengan tipe data 'string
void myinit(const char*title)
{
	glutCreateWindow(title);
	glutDisplayFunc(display);
	glutKeyboardFunc(myKeyboard);
	glLoadIdentity();
	glMatrixMode(GL_PROJECTION);
	gluOrtho2D(0.0,50.0,0.0,50.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(1.0,1.0,1.0,1.0);
	glColor3f(0.0,0.0,0.0);
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(400,400);
	glutInitWindowPosition(100,100);
	myinit("2406179_Neng_isan_lopiani");
	glutMainLoop();
	return 0;
	
}


