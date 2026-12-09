#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>


// Disegna una freccia con la punta nell'origine
void drawArrow()
{
    glBegin(GL_TRIANGLE_FAN);

        // Centro della figura
        glVertex2f(0.0, 0.0);

        // Contorno della freccia
        glVertex2f(-0.70,  0.10);
        glVertex2f(-0.70, -0.10);
        glVertex2f(-0.25, -0.10);
        glVertex2f(-0.25, -0.25);
        glVertex2f( 0.00,  0.00);
        glVertex2f(-0.25,  0.25);
        glVertex2f(-0.25,  0.10);
        glVertex2f(-0.70,  0.10);

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    //per evitare problemi di buffer, dichiaro le varie trasformazioni di modellazione solo una volta, e non dentro la funzione di disegno, facendo così se devo chiamare ad esempio una traslazione, uso solo glTranslatef() e non tocco le altre due funzioni di modellazione, che rimangono invariate
    drawArrow();
    glFlush();
}


// Tasti normali
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        // Rotazione antioraria
        case 'a':
        case 'A':
            glRotatef(5, 0.0, 0.0, 1.0);
            break;

        // Rotazione oraria
        case 'd':
        case 'D':
            glRotatef(-5, 0.0, 0.0, 1.0);
            break;

        // Aumenta dimensione
        case '+':
            
                glScalef(1.1, 1.1, 1.0);
            break;

        // Diminuisce dimensione
        case '-':
            
            glScalef(0.9, 0.9, 1.0);
            
            break;

        // ESC
        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}


// Tasti speciali: frecce
void specialKeys(int key, int x, int y)
{
    switch (key)
    {
        case GLUT_KEY_RIGHT:
            glTranslatef(0.1, 0.0, 0.0);
            break;

        case GLUT_KEY_LEFT:
            glTranslatef(-0.1, 0.0, 0.0);
            break;

        case GLUT_KEY_UP:
            glTranslatef(0.0, 0.1, 0.0);
            break;

        case GLUT_KEY_DOWN:
            glTranslatef(0.0, -0.1, 0.0);
            break;
    }

    glutPostRedisplay();
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow(argv[0]);

    // Callback
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutMainLoop();

    return 0;
}