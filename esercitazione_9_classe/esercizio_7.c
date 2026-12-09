#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

void init() {
    glClearColor(1, 1, 1, 1);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_AUTO_NORMAL);
    glEnable(GL_NORMALIZE);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Posizione della telecamera
    gluLookAt(
        5, 1, 8,
        0, -0.5, 0,
        0, 1, 0
    );

    // TRONCO
    glPushMatrix();
    
        glTranslatef(0, -1.5, 0);
        glScalef(0.4, 0.6, 0.4);
        
        glutSolidCube(1);

    glPopMatrix();

    // RAMO INFERIORE
    glPushMatrix();

        glTranslatef(0, -1.2, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.9, 1.5, 30, 30);

    glPopMatrix();

    // RAMO CENTRALE
    glPushMatrix();

        glTranslatef(0, -0.6, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.7, 1.3, 30, 30);

    glPopMatrix();

    // RAMO SUPERIORE
    glPushMatrix();

        glTranslatef(0, 0, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.5, 1.1, 30, 30);

    glPopMatrix();

    // STELLA
    glPushMatrix();

        glTranslatef(0, 1.2, 0);

        glutSolidSphere(0.15, 20, 20);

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

    gluPerspective(60, (float)w / h, 1, 50);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 7 - Albero di Natale");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
