#define _USE_MATH_DEFINES
#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>


float angleX = 0.0f;
float angleY = 0.0f;
float radius = 15.0f;

bool isPerspective = true;
bool showWireframe = false;


struct Vertex { GLfloat x, y, z; };
std::vector<Vertex> surfaceVertices;


void generateSurface() {
    surfaceVertices.clear();
    float step = 0.2f;
    for (float x = 0; x <= 5.0f; x += step) {
        for (float y = -5.0f; y <= 5.0f; y += step) {
            float z = sin(y) * sqrt(x);
            surfaceVertices.push_back({x - 2.5f, z + 2.0f, y});
        }
    }
}


void drawSurface() {
    glDisable(GL_LIGHTING);
    glLineWidth(1.2f);

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, sizeof(Vertex), &surfaceVertices[0]);

    int rows = 26;
    int cols = 51;

    for (int i = 0; i < rows; ++i) {
        glBegin(GL_LINE_STRIP);
        for (int j = 0; j < cols; ++j) {
            Vertex &v = surfaceVertices[i * cols + j];
            float colorFactor = (float)j / (cols - 1);
            glColor3f(0.6f * (1-colorFactor) + 0.8f * colorFactor, 0.0f, 0.5f + 0.5f*colorFactor); // фіолетово-рожевий градієнт
            glVertex3f(v.x, v.y, v.z);
        }
        glEnd();
    }

    glDisableClientState(GL_VERTEX_ARRAY);
    glEnable(GL_LIGHTING);
}


void init() {
    glClearColor(0.1f, 0.05f, 0.2f, 1.0f); // темний фіолетовий фон
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    GLfloat light_pos[] = { 10.0f, 10.0f, 10.0f, 1.0f };
    GLfloat light_diffuse[] = { 1.0f, 0.8f, 1.0f, 1.0f }; // рожево-фіолетове світло
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);

    generateSurface();
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float ratio = (float)glutGet(GLUT_WINDOW_WIDTH) / (float)glutGet(GLUT_WINDOW_HEIGHT);
    if (isPerspective) gluPerspective(50.0f, ratio, 0.1f, 100.0f);
    else {
        float orthoRange = 10.0f;
        if (ratio >= 1.0)
            glOrtho(-orthoRange*ratio, orthoRange*ratio, -orthoRange, orthoRange, 0.1, 100.0);
        else
            glOrtho(-orthoRange, orthoRange, -orthoRange/ratio, orthoRange/ratio, 0.1, 100.0);
    }


    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    float camX = radius * cos(angleY) * sin(angleX);
    float camY = radius * sin(angleY);
    float camZ = radius * cos(angleY) * cos(angleX);
    gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);


    glColor3f(0.4f,0.0f,0.5f);
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, -0.5f, -5.0f);
    glVertex3f( 5.0f, -0.5f, -5.0f);
    glVertex3f( 5.0f, -0.5f,  5.0f);
    glVertex3f(-5.0f, -0.5f,  5.0f);
    glEnd();


    glPushMatrix();
    glTranslatef(-4.0f, 1.0f, 0.0f);
    glScalef(1.5f,1.5f,1.5f);
    glColor3f(0.8f, 0.2f, 0.7f);
    if (showWireframe) glutWireOctahedron(); else glutSolidOctahedron();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(4.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 0.6f, 0.9f);
    if (showWireframe) glutWireSphere(1.2,20,20); else glutSolidSphere(1.2,20,20);
    glPopMatrix();


    drawSurface();

    glutSwapBuffers();
}


void specialKeys(int key,int x,int y){
    switch(key){
        case GLUT_KEY_LEFT: angleX-=0.05f; break;
        case GLUT_KEY_RIGHT: angleX+=0.05f; break;
        case GLUT_KEY_UP: if(angleY<M_PI/2.0f-0.05f) angleY+=0.05f; break;
        case GLUT_KEY_DOWN: if(angleY>-M_PI/2.0f+0.05f) angleY-=0.05f; break;
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key,int x,int y){
    switch(key){
        case 27: exit(0); break;
        case 'p': case 'P': isPerspective=true; break;
        case 'o': case 'O': isPerspective=false; break;
        case 'w': case 'W': showWireframe=!showWireframe; break;
    }
    glutPostRedisplay();
}

void reshape(int w,int h){ glViewport(0,0,w,h); }

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("3D Scene: Violet & Pink");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    std::cout << "Controls: Arrow keys = camera, P/O = projection, W = wireframe toggle, Esc = exit\n";

    glutMainLoop();
    return 0;
}
