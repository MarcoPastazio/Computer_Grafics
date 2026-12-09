#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static float angolo = 30.0f;

void quadrato(void) {
    glBegin(GL_QUADS);
    glVertex2f(-0.2f, -0.2f);
    glVertex2f( 0.2f, -0.2f);
    glVertex2f( 0.2f,  0.2f);
    glVertex2f(-0.2f,  0.2f);
    glEnd();
}

/*

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(-0.55f, 0.0f, 0.0f);
    glRotatef(angolo, 0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 0.25f, 0.15f);
    quadrato();
    glTranslatef(1.1f, 0.0f, 0.0f);
    glColor3f(0.2f, 0.65f, 1.0f);
    quadrato();

    glutSwapBuffers();
}

*/

void display(void) {
    /*
        rispetto al codice del prof che lo copiero sopra, 
        per esercizio si sono fatte queste modifiche:
    */
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); //per il refresh
    glTranslatef(-0.55f, 0.0f, 0.0f);
    //qua aggiungo il primo push per salvarmi la rotazione solo del primo
    glPushMatrix();
        glRotatef(angolo, 0.0f, 0.0f, 1.0f);
        glColor3f(1.0f, 0.25f, 0.15f);
        quadrato();
    glPopMatrix();
    //faccio la pop e faccio la push per operare sul secondo quadrato
    //però teoricamente dato che noi abbiamo dichiarato precedentemente loadidentity noi la seconda chiamata la possiamo anche non fare
    glPushMatrix();
        glTranslatef(1.1f, 0.0f, 0.0f);
        glColor3f(0.2f, 0.65f, 1.0f);
        quadrato();
    glPopMatrix();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h < 1) h = 1;
    if (w < 1) w = 1;
    glViewport(0, 0, w, h);
    double a = (double)w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (a >= 1.0) glOrtho(-a, a, -1, 1, -1, 1);
    else glOrtho(-1, 1, -1/a, 1/a, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutInitWindowSize(900, 600);
    int window = glutCreateWindow("Esempio Stack");
    glClearColor(0,0,0,1);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}