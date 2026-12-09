/*
 * Obiettivo 1 + 2: mesh poligonale animata di
 *     y = 2*sin(r - k*pi/32) / (r - k*pi/32),   r = sqrt(x^2+z^2)
 * con x,z in [-10,10]. Strisce di quadrilateri + normale per poligono (Newell).
 * k cresce ogni 32 ms; doppio buffer.
 * 
 * Comandi: frecce = ruota camera, + / - = zoom, w = wireframe/pieno, ESC = esci
 */

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#define PI 3.1415926


#define N    200          /* quanto è dettagliata la mesh */
#define LATO 20.0f       /* lato della griglia: x,z in [-10,10] */

float angX = 25.0f, angY = 0.0f, dist = 24.0f;   /* camera (coordinate sferiche) */
int wire = 0;
int k = 0;                                        /* parametro dell'animazione */

/* La funzione. Il limite di sin(d)/d per d -> 0 vale 1, quindi y -> 2. */
float f(float x, float z)
{
    float d = sqrtf(x * x + z * z) - k * (float) PI / 32.0f;
    if (fabsf(d) < 1e-6f) return 2.0f; //serve a evitare la divisione su 0 per la riga successiva
    return 2.0f * sinf(d) / d;
}

/* Metodo di Newell: normale di un poligono con n vertici */
void newell(float v[][3], int n, float out[3])
{
    float nx = 0, ny = 0, nz = 0, len;
    int i;
    for (i = 0; i < n; i++) {
        int j = (i + 1) % n;
        nx += (v[i][1] - v[j][1]) * (v[i][2] + v[j][2]);
        ny += (v[i][2] - v[j][2]) * (v[i][0] + v[j][0]);
        nz += (v[i][0] - v[j][0]) * (v[i][1] + v[j][1]);
    }
    len = sqrtf(nx * nx + ny * ny + nz * nz);
    if (len > 0) { nx /= len; ny /= len; nz /= len; }
    out[0] = nx; out[1] = ny; out[2] = nz;
}

void disegnaMesh(void)
{
    const float passo = LATO / N;
    int i, j;

    for (i = 0; i < N; i++) {                    /* una striscia per ogni i (lungo z) */
        float z0 = -LATO / 2 + i * passo;
        float z1 = z0 + passo;

        glBegin(GL_QUAD_STRIP);
        glVertex3f(-LATO / 2, f(-LATO / 2, z0), z0);
        glVertex3f(-LATO / 2, f(-LATO / 2, z1), z1);

        for (j = 0; j < N; j++) {                /* un quadrilatero per ogni j (lungo x) */
            float x0 = -LATO / 2 + j * passo;
            float x1 = x0 + passo;
            float v[4][3], nrm[3];

            /* antiorario visto dall'alto (+y) => normale verso l'alto */
            v[0][0] = x0; v[0][1] = f(x0, z0); v[0][2] = z0;
            v[1][0] = x0; v[1][1] = f(x0, z1); v[1][2] = z1;
            v[2][0] = x1; v[2][1] = f(x1, z1); v[2][2] = z1;
            v[3][0] = x1; v[3][1] = f(x1, z0); v[3][2] = z0;

            newell(v, 4, nrm);
            glNormal3fv(nrm);

            glVertex3fv(v[3]);
            glVertex3fv(v[2]);
        }
        glEnd();
    }
}

void display(void)
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, wire ? GL_LINE : GL_FILL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_FLAT);

    float ax = angX * (float) PI / 180.0f;      /* elevazione */
    float ay = angY * (float) PI / 180.0f;      /* azimut */

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(dist * cosf(ax) * sinf(ay),        /* occhio */
              dist * sinf(ax),
              dist * cosf(ax) * cosf(ay),
              0.0, 0.0, 0.0,                     /* punto osservato */
              0.0, 1.0, 0.0);                    /* "su" */


    disegnaMesh();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 200.0);
}

 void timer(int valore)
{
    (void)valore;
    k = (k + 1) % 256;                 /* 64 passi = periodo 2*pi: animazione ciclica */
    glutPostRedisplay();
    glutTimerFunc(32, timer, 0);      /* si riarma */
}

void keyboard(unsigned char c, int x, int y)
{
    (void)x; (void)y;
    switch (c) {
    case 27:  exit(0);
    case '+': dist -= 1.0f; break;
    case '-': dist += 1.0f; break;
    case 'w': wire = !wire; break;
    }
    glutPostRedisplay();
}

void special(int key, int x, int y)
{
    (void)x; (void)y;
    switch (key) {
    case GLUT_KEY_UP:    angX += 5; break;
    case GLUT_KEY_DOWN:  angX -= 5; break;
    case GLUT_KEY_LEFT:  angY += 5; break;
    case GLUT_KEY_RIGHT: angY -= 5; break;
    }
    if (angX > 60.0f)  angX = 60.0f;             /* evita la vista degenere ai poli */
    if (angX < -60.0f) angX = -60.0f;
    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Mesh animata");

    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);
    

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutTimerFunc(32, timer, 0);
    glutMainLoop();
    return 0;
}