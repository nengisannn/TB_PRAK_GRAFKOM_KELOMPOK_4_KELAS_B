#include <GL/glut.h>

struct Vector
{
	float x, y, z;
	Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};

GLfloat light_position[4] = {0.0, 1.5, 0.0, 1.0};

class Cube
{
	private:
		GLfloat angleY = 0.0;
		Vector *pos;
	public:
		Cube(Vector &position) : pos(&position) {
		}
		
		void onTick()
		{
			angleY += 0.01;
		}
		void generate()
		{
			glPushMatrix();
			glTranslatef(pos->x, pos->y, pos->z);
			glRotatef(angleY, 1.0, 1.0, 1.0);
			
			// Set material properties for solid appearance with lighting
			GLfloat diffuse[4] = {0.8, 0.8, 0.8, 1.0};  // Diffuse color (gray)
			GLfloat ambient[4] = {0.2, 0.2, 0.2, 1.0};  // Ambient color
			GLfloat specular[4] = {1.0, 1.0, 1.0, 1.0}; // Specular color
			GLfloat shininess = 50.0;                    // Shininess
			
			glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
			glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
			glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
			glMaterialf(GL_FRONT, GL_SHININESS, shininess);
			
			glBegin(GL_QUADS);
			// Muka depan
			glNormal3f(0.0f, 0.0f, 1.0f);
			glVertex3f(-1.0, -1.0, 1.0f);
			glVertex3f(1.0, -1.0, 1.0f);
			glVertex3f(1.0, 1.0, 1.0f);
			glVertex3f(-1.0, 1.0, 1.0f);
			
			// Muka belakang
			glNormal3f(0.0f, 0.0f, -1.0f);
			glVertex3f(-1.0, -1.0, -1.0f);
			glVertex3f(-1.0, 1.0, -1.0f);
			glVertex3f(1.0, 1.0, -1.0f);
			glVertex3f(1.0, -1.0, -1.0f);
			
			// Muka atas
			glNormal3f(0.0f, 1.0f, 0.0f);
			glVertex3f(-1.0, 1.0, -1.0f);
			glVertex3f(-1.0, 1.0, 1.0f);
			glVertex3f(1.0, 1.0, 1.0f);
			glVertex3f(1.0, 1.0, -1.0f);
			
			// Muka bawah
			glNormal3f(0.0f, -1.0f, 0.0f);
			glVertex3f(-1.0, -1.0, -1.0f);
			glVertex3f(1.0, -1.0, -1.0f);
			glVertex3f(1.0, -1.0, 1.0f);
			glVertex3f(-1.0, -1.0, 1.0f);
			
			// Muka kanan
			glNormal3f(1.0f, 0.0f, 0.0f);  // Corrected normal for right face
			glVertex3f(1.0, -1.0, -1.0f);
			glVertex3f(1.0, 1.0, -1.0f);
			glVertex3f(1.0, 1.0, 1.0f);
			glVertex3f(1.0, -1.0, 1.0f);
			
			// Muka kiri
			glNormal3f(-1.0f, 0.0f, 0.0f);  // Corrected normal for left face
			glVertex3f(-1.0, -1.0, -1.0f);
			glVertex3f(-1.0, -1.0, 1.0f);
			glVertex3f(-1.0, 1.0, 1.0f);
			glVertex3f(-1.0, 1.0, -1.0f);
			glEnd();
			
			glPopMatrix();				
		}
};

Cube *object;

void idle()
{
	object->onTick();
	glutPostRedisplay();  // Ensure redisplay in idle
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	// Draw light position as a solid sphere instead of wire lines and points
	glDisable(GL_LIGHTING);
	glColor3f(1.0, 1.0, 0.0);  // Yellow color for light source
	glPushMatrix();
	glTranslatef(light_position[0], light_position[1], light_position[2]);
	glutSolidSphere(0.1, 10, 10);  // Solid sphere to represent light
	glPopMatrix();
	glEnable(GL_LIGHTING);
	
	object->generate();
	glutSwapBuffers();
}

void myKeyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
		case 'w' :
			light_position[2] -= 0.1;
		break;
		case 's' :
			light_position[2] += 0.1;
		break;
		case 'd' :
			light_position[0] += 0.1;
		break;
		case 'a' :
			light_position[0] -= 0.1;
		break;
		case 'r' :
			light_position[0] = 0.0;
			light_position[2] = 0.0;
		break;		
	}
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);
	glutPostRedisplay();
}

void inisialisasi()
{
	// pencahayaan
	GLfloat light_diffuse[4] = {1.0, 1.0, 1.0, 1.0};
	GLfloat light_ambient[4] = {0.0, 0.0, 0.0, 0.0};
	GLfloat light_specular[4] = {1.0, 1.0, 1.0, 1.0};
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);
	
	glEnable(GL_LIGHT0);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective(45.0, 1.0, 1.0, 50.0);
	gluLookAt(0.0, 4.0, 6.0,
				0.0, 0.0, 0.0,
				0.0, 1.0, 0.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(0.1, 0.1, 0.1, 1.0);
	object = new Cube(*new Vector(0.0, 0.0, 0.0));
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(50, 0);
	glutCreateWindow("3D Cube Model");
	glutDisplayFunc(display);
	glutKeyboardFunc(myKeyboard);
	glutIdleFunc(idle);
	inisialisasi();
	glutMainLoop();
	return 0;
}
