#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdlib.h>
#include <math.h>

// Rotazione della telecamera
float angX = 15.0f;
float angY = 0.0f;

// Distanza della telecamera
float dist = 12.0f;

// Colori dei materiali
GLfloat rossoAmb[] = {0.3f, 0.0f, 0.0f, 1.0f};
GLfloat rossoDiff[] = {1.0f, 0.0f, 0.0f, 1.0f};
GLfloat biancoSpec[] = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat nessunaEm[] = {0.0f, 0.0f, 0.0f, 1.0f};

GLfloat bluAmb[] = {0.0f, 0.0f, 0.2f, 1.0f};
GLfloat bluDiff[] = {0.0f, 0.0f, 1.0f, 1.0f};
GLfloat bluSpec[] = {0.05f, 0.05f, 0.05f, 1.0f};

GLfloat gialloAmb[] = {0.3f, 0.3f, 0.0f, 1.0f};
GLfloat gialloDiff[] = {1.0f, 1.0f, 0.0f, 1.0f};
GLfloat gialloEm[] = {1.0f, 1.0f, 0.0f, 1.0f};

// Proprietà delle luci
GLfloat luceAmb[] = {0.15f, 0.15f, 0.15f, 1.0f};
GLfloat luceDiff[] = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat luceSpec[] = {1.0f, 1.0f, 1.0f, 1.0f};

void init()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    // Attivazione illuminazione
    glEnable(GL_LIGHTING);

    // Prima luce: vicino alla sfera
    glEnable(GL_LIGHT0);

    glLightfv(GL_LIGHT0, GL_AMBIENT, luceAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luceDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luceSpec);

    // Seconda luce: vicino al cono
    glEnable(GL_LIGHT1);

    glLightfv(GL_LIGHT1, GL_AMBIENT, luceAmb);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luceDiff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luceSpec);

    // Normali corrette
    glEnable(GL_NORMALIZE);

}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Calcolo posizione della telecamera
    float radX = angX * 3.14159f / 180.0f;
    float radY = angY * 3.14159f / 180.0f;

    float x = dist * sin(radY) * cos(radX);
    float y = dist * sin(radX);
    float z = dist * cos(radY) * cos(radX);

    // Telecamera che guarda il centro della scena
    gluLookAt(x, y, z,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);

    // Posizione delle due luci
    GLfloat posLuce0[] = {-3.0f, 2.0f, 2.0f, 1.0f};
    GLfloat posLuce1[] = { 0.0f, 2.0f, 2.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuce0);
    glLightfv(GL_LIGHT1, GL_POSITION, posLuce1);

    //sfera rossa lucida

    glMaterialfv(GL_FRONT, GL_AMBIENT, rossoAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, rossoDiff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, biancoSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 100.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, nessunaEm);

    glPushMatrix();
        glTranslatef(-3.0f, 0.0f, 0.0f);
        glutSolidSphere(1.0, 30, 30);
    glPopMatrix();

    //cono blu matto

    glMaterialfv(GL_FRONT, GL_AMBIENT, bluAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, bluDiff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, bluSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 5.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, nessunaEm);

    glPushMatrix();
        glTranslatef(0.0f, -1.0f, 0.0f);
        glutSolidCone(1.0, 2.0, 30, 30);
    glPopMatrix();

    //toro giallo sosforescente

    glMaterialfv(GL_FRONT, GL_AMBIENT, gialloAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, gialloDiff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, nessunaEm);
    glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, gialloEm);

    glPushMatrix();
        glTranslatef(3.0f, 0.0f, 0.0f);
        glutSolidTorus(0.3, 0.9, 30, 30);
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60.0, (float)w / h, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char t, int x, int y)
{
    (void)x;
    (void)y;

    switch (t)
    {
        case 27:
            exit(0);
            break;

        case '+':
            dist -= 0.5f;
            break;

        case '-':
            dist += 0.5f;
            break;

        case 'r':
            angX = 15.0f;
            angY = 0.0f;
            dist = 12.0f;
            break;
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
        case GLUT_KEY_UP:
            angX -= 5.0f;
            if (angX < -80.0f)
                angX = -80.0f;
            break;

        case GLUT_KEY_DOWN:
            angX += 5.0f;
            if (angX > 80.0f)
                angX = 80.0f;
            break;

        case GLUT_KEY_LEFT:
            angY -= 5.0f;
            break;

        case GLUT_KEY_RIGHT:
            angY += 5.0f;
            break;
    }

    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 1 - Materiali OpenGL");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutMainLoop();

    return 0;
}
