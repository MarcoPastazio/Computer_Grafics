#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#define PI 3.1415926

#define N    200
#define LATO 20.0f

float angX = 35.0f, angY = 0.0f, dist = 28.0f;
int wire = 0;

float f(float x, float z)
{
    //l'equazione che il prof ha dato come esercizio
    float r = sqrtf(x * x + z * z);// radice quadrata di x^2 + z^2
    if (r < 1e-6f) return 2.0f; //serve a evitare la divisione su 0 per la riga successiva
    return 2.0f * sinf(r) / r; //(2*sen(x^2+z^2)^1/2)/(x^2+z^2)^1/2
}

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
        /* prima coppia di vertici della striscia */
        glVertex3f(-LATO / 2, f(-LATO / 2, z0), z0);
        glVertex3f(-LATO / 2, f(-LATO / 2, z1), z1);

        for (j = 0; j < N; j++) {                /* un quadrilatero per ogni j (lungo x) */
            float x0 = -LATO / 2 + j * passo;
            float x1 = x0 + passo;
            float v[4][3], nrm[3];

            /* ordine antiorario visto dall'alto (+y) => normale verso l'alto */
            v[0][0] = x0; v[0][1] = f(x0, z0); v[0][2] = z0;
            v[1][0] = x0; v[1][1] = f(x0, z1); v[1][2] = z1;
            v[2][0] = x1; v[2][1] = f(x1, z1); v[2][2] = z1;
            v[3][0] = x1; v[3][1] = f(x1, z0); v[3][2] = z0;

            newell(v, 4, nrm);//stiamo andando a modificare nrm per metterci i risultati calcolari i newell
            glNormal3fv(nrm);

            /* nuova coppia della striscia: v3 poi v2 */
            glVertex3fv(v[3]);
            glVertex3fv(v[2]);
        }
        glEnd();
    }
}

void display(void)
{
    
    glPolygonMode(GL_FRONT_AND_BACK, wire ? GL_LINE : GL_FILL);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_FLAT);

    float ax = angX * (float)PI / 180.0f;   /* elevazione */
    float ay = angY * (float)PI / 180.0f;   /* azimut */

    float eyeX = dist * cosf(ax) * sinf(ay);
    float eyeY = dist * sinf(ax);
    float eyeZ = dist * cosf(ax) * cosf(ay);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(eyeX, eyeY, eyeZ,    /* posizione della camera */
              0.0, 0.0, 0.0,       /* punto osservato: l'origine */
              0.0, 1.0, 0.0);      /* direzione "su" */

    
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

void keyboard(unsigned char k, int x, int y)
{
    (void)x; (void)y;
    switch (k) {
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
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Obiettivo 1 - funzione");

    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutMainLoop();
    return 0;
}