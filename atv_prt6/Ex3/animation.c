#include <GL/glut.h>
#include <math.h>

// controle para a curva única da camera
GLfloat ctrlpoints[4][3] = {
    { 0.0, 7.0, -10.0}, // comeca atras, no alto e distante
    {-15.0, 6.0, 0.0},  // puxa a camera para uma curva ampla pela esquerda
    {15.0, 3.0, 5.0},   // puxa a camera pela direita e para a frente
    { 0.0, 1.5, -3.0}   // termina atras, baixo e bem mais perto
};

// controlar o progresso da animacao
float t_anim = 0.0;

// calcular um ponto na curva de bezier cubica
void get_bezier_point(float t, float *p, GLfloat cp[4][3])
{
    float one_minus_t = 1.0 - t;
    float b0 = one_minus_t * one_minus_t * one_minus_t;
    float b1 = 3 * t * one_minus_t * one_minus_t;
    float b2 = 3 * t * t * one_minus_t;
    float b3 = t * t * t;

    p[0] = b0*cp[0][0] + b1*cp[1][0] + b2*cp[2][0] + b3*cp[3][0];
    p[1] = b0*cp[0][1] + b1*cp[1][1] + b2*cp[2][1] + b3*cp[3][1];
    p[2] = b0*cp[0][2] + b1*cp[1][2] + b2*cp[2][2] + b3*cp[3][2];
}

void init(void)
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
}

void draw_scene()
{
    glPushMatrix();
    glColor3f(1.0, 0.0, 0.0);
    glutSolidSphere(1.0, 32, 32);
    glPopMatrix();
}

void draw_camera_path()
{
    float p[3];
    glDisable(GL_LIGHTING);
    glBegin(GL_LINE_STRIP);

    glColor3f(1.0, 1.0, 1.0);
    for (int i = 0; i <= 100; i++) {
        get_bezier_point(i / 100.0, p, ctrlpoints);
        glVertex3fv(p);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float t_eased = t_anim * t_anim;
    float cameraPos[3];
    get_bezier_point(t_eased, cameraPos, ctrlpoints);

    gluLookAt(cameraPos[0], cameraPos[1], cameraPos[2],
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);

    draw_scene();
    draw_camera_path();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei) w, (GLsizei) h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat) w/(GLfloat) h, 1.0, 40.0);
}

void idle()
{
    t_anim += 0.003;
    if (t_anim > 1.0) {
        t_anim = 0.0;
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key) {
        case 27:
            exit(0);
            break;
    }
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
