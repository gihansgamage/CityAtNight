#include <GLUT/glut.h>
// #include <GL/glu.h>
// #include <GL/gl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Global variables for camera control
float cameraAngleX = -20.0f;
float cameraAngleY = 45.0f;
float cameraDistance = 25.0f;
float cameraPosX = 0.0f;
float cameraPosY = 5.0f;
float cameraPosZ = 0.0f;
int lastMouseX, lastMouseY;
bool mousePressed = false;

// Animation variables
float time_val = 0.0f;
float vehiclePos = 0.0f;

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    
    glViewport(0, 0, 800, 600);
    
    // Dark night sky
    glClearColor(0.05f, 0.05f, 0.15f, 1.0f);
    
    // Ambient light (very low for night scene)
    GLfloat ambientLight[] = {0.1f, 0.1f, 0.2f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);
    
    // Enable fog for atmosphere
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogf(GL_FOG_START, 20.0f);
    glFogf(GL_FOG_END, 50.0f);
    GLfloat fogColor[] = {0.1f, 0.1f, 0.3f, 1.0f};
    glFogfv(GL_FOG_COLOR, fogColor);
}

void drawGround() {
    // Main road
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-50.0f, 0.0f, -2.0f);
    glVertex3f(50.0f, 0.0f, -2.0f);
    glVertex3f(50.0f, 0.0f, 2.0f);
    glVertex3f(-50.0f, 0.0f, 2.0f);
    glEnd();
    
    // Road lines
    glColor3f(1.0f, 1.0f, 1.0f);
    for(int i = -10; i < 10; i++) {
        glBegin(GL_QUADS);
        glVertex3f(i*5.0f, 0.01f, -0.1f);
        glVertex3f(i*5.0f + 2.0f, 0.01f, -0.1f);
        glVertex3f(i*5.0f + 2.0f, 0.01f, 0.1f);
        glVertex3f(i*5.0f, 0.01f, 0.1f);
        glEnd();
    }
    
    // Road edge lights (embedded in road)
    for(int i = -8; i <= 8; i++) {
        // Left side road lights
        glPushMatrix();
        glTranslatef(i * 6.0f, 0.02f, -1.8f);
        float roadLightIntensity = 0.7f + sin(time_val + i * 0.5f) * 0.3f;
        glColor3f(0.0f, 0.8f * roadLightIntensity, 1.0f * roadLightIntensity); // Blue road lights
        glScalef(0.3f, 0.05f, 0.1f);
        glutSolidCube(1.0);
        glPopMatrix();
        
        // Right side road lights
        glPushMatrix();
        glTranslatef(i * 6.0f, 0.02f, 1.8f);
        glColor3f(0.0f, 0.8f * roadLightIntensity, 1.0f * roadLightIntensity);
        glScalef(0.3f, 0.05f, 0.1f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
    
    // Ground/sidewalks
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-50.0f, 0.0f, -20.0f);
    glVertex3f(50.0f, 0.0f, -20.0f);
    glVertex3f(50.0f, 0.0f, 20.0f);
    glVertex3f(-50.0f, 0.0f, 20.0f);
    glEnd();
    
    // Sidewalk edge lights
    for(int i = -6; i <= 6; i++) {
        glPushMatrix();
        glTranslatef(i * 8.0f, 0.05f, 4.0f);
        float edgeLightIntensity = 0.5f + sin(time_val * 0.5f + i) * 0.2f;
        glColor3f(1.0f * edgeLightIntensity, 0.5f * edgeLightIntensity, 0.0f); // Orange edge lights
        glutSolidSphere(0.1f, 8, 8);
        glPopMatrix();
        
        glPushMatrix();
        glTranslatef(i * 8.0f, 0.05f, -4.0f);
        glColor3f(1.0f * edgeLightIntensity, 0.5f * edgeLightIntensity, 0.0f);
        glutSolidSphere(0.1f, 8, 8);
        glPopMatrix();
    }
}

void drawBuilding(float x, float z, float width, float height, float depth, 
                  float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, height/2, z);
    glColor3f(r, g, b);
    glScalef(width, height, depth);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Building windows (glowing) - Front face
    int windowsX = (int)(width / 2);
    int windowsY = (int)(height / 3);
    
    for(int i = 0; i < windowsX; i++) {
        for(int j = 0; j < windowsY; j++) {
            if(rand() % 3 == 0) { // Random lit windows
                glPushMatrix();
                glTranslatef(x - width/2 + (i+0.5f) * (width/windowsX), 
                           j * (height/windowsY) + 2.0f, 
                           z + depth/2 + 0.01f);
                
                // Vary window colors for more interest
                float windowBrightness = 0.8f + (rand() % 100) / 500.0f;
                if(rand() % 4 == 0) {
                    glColor3f(1.0f * windowBrightness, 0.5f * windowBrightness, 0.2f * windowBrightness); // Orange
                } else if(rand() % 3 == 0) {
                    glColor3f(0.2f * windowBrightness, 1.0f * windowBrightness, 0.8f * windowBrightness); // Cyan
                } else {
                    glColor3f(0.9f * windowBrightness, 0.9f * windowBrightness, 1.0f * windowBrightness); // White
                }
                
                glScalef(0.5f, 1.0f, 0.1f);
                glutSolidCube(1.0);
                glPopMatrix();
            }
        }
    }
    
    // Side windows
    for(int i = 0; i < (int)(depth / 2); i++) {
        for(int j = 0; j < windowsY; j++) {
            if(rand() % 4 == 0) { // Fewer side windows
                glPushMatrix();
                glTranslatef(x + width/2 + 0.01f, 
                           j * (height/windowsY) + 2.0f, 
                           z - depth/2 + (i+0.5f) * (depth/(int)(depth/2)));
                
                float windowBrightness = 0.6f + (rand() % 100) / 500.0f;
                glColor3f(0.7f * windowBrightness, 0.8f * windowBrightness, 1.0f * windowBrightness);
                glScalef(0.1f, 1.0f, 0.5f);
                glutSolidCube(1.0);
                glPopMatrix();
            }
        }
    }
    
    // Building top lights (antenna/beacon)
    if(height > 15.0f) { // Only on tall buildings
        glPushMatrix();
        glTranslatef(x, height + 0.5f, z);
        
        // Blinking effect
        float blink = sin(time_val * 2.0f + x) * 0.5f + 0.5f;
        glColor3f(1.0f * blink, 0.2f, 0.2f * blink); // Red beacon
        glutSolidSphere(0.2f, 10, 10);
        glPopMatrix();
        
        // Antenna
        glPushMatrix();
        glTranslatef(x, height + 0.5f, z);
        glColor3f(0.3f, 0.3f, 0.3f);
        GLUquadric* quad = gluNewQuadric();
        glRotatef(-90, 1, 0, 0);
        gluCylinder(quad, 0.05, 0.05, 2.0, 6, 2);
        gluDeleteQuadric(quad);
        glPopMatrix();
    }

    // Building facade lighting strips (new feature)
    // Vertical light strips on building edges
    for(int strip = 0; strip < 2; strip++) {
        float stripX = x + (strip == 0 ? -width/2 : width/2);
        for(int i = 0; i < (int)(height / 3); i++) {
            glPushMatrix();
            glTranslatef(stripX + (strip == 0 ? -0.02f : 0.02f), 
                        i * 3.0f + 1.5f, z);
            
            float stripIntensity = 0.6f + sin(time_val * 0.8f + x + i) * 0.4f;
            glColor3f(0.3f * stripIntensity, 0.6f * stripIntensity, 1.0f * stripIntensity); // Blue strips
            glScalef(0.05f, 2.0f, depth * 0.8f);
            glutSolidCube(1.0);
            glPopMatrix();
        }
    }

    // Building corner accent lights
    for(int corner = 0; corner < 4; corner++) {
        float cornerX = x + (corner % 2 == 0 ? -width/2 : width/2);
        float cornerZ = z + (corner < 2 ? -depth/2 : depth/2);
        
        glPushMatrix();
        glTranslatef(cornerX, height * 0.8f, cornerZ);
        float cornerGlow = 0.5f + sin(time_val * 1.2f + corner * 1.5f) * 0.3f;
        glColor3f(1.0f * cornerGlow, 0.8f * cornerGlow, 0.2f * cornerGlow); // Golden corner lights
        glutSolidSphere(0.15f, 8, 8);
        glPopMatrix();
    }
}

void drawBuildings() {
    // Skyscrapers
    drawBuilding(-15.0f, 10.0f, 3.0f, 20.0f, 3.0f, 0.2f, 0.2f, 0.3f);
    drawBuilding(-10.0f, 15.0f, 4.0f, 25.0f, 4.0f, 0.1f, 0.1f, 0.2f);
    drawBuilding(-5.0f, 12.0f, 2.5f, 18.0f, 2.5f, 0.2f, 0.1f, 0.3f);
    drawBuilding(5.0f, 14.0f, 3.5f, 22.0f, 3.5f, 0.1f, 0.2f, 0.2f);
    drawBuilding(10.0f, 11.0f, 3.0f, 16.0f, 3.0f, 0.2f, 0.2f, 0.1f);
    drawBuilding(15.0f, 13.0f, 4.0f, 24.0f, 4.0f, 0.1f, 0.1f, 0.3f);
    
    // Smaller buildings
    drawBuilding(-8.0f, 8.0f, 2.0f, 8.0f, 2.0f, 0.3f, 0.2f, 0.2f);
    drawBuilding(8.0f, 9.0f, 2.5f, 10.0f, 2.5f, 0.2f, 0.3f, 0.2f);
    drawBuilding(-20.0f, 8.0f, 2.0f, 12.0f, 2.0f, 0.2f, 0.2f, 0.4f);
    drawBuilding(20.0f, 7.0f, 2.0f, 14.0f, 2.0f, 0.3f, 0.1f, 0.2f);
}

void drawVehicle(float x, float z, float r, float g, float b, float direction) {
    glPushMatrix();
    glTranslatef(x, 0.3f, z);
    glRotatef(direction, 0.0f, 1.0f, 0.0f); // Rotate based on direction
    
    // Car body
    glColor3f(r, g, b);
    glScalef(2.0f, 0.6f, 1.0f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Headlights (front of car)
    float headlightX = x + cos(direction * M_PI / 180.0f) * 1.0f;
    float headlightZ = z + sin(direction * M_PI / 180.0f) * 1.0f;
    
    // Left headlight
    glPushMatrix();
    glTranslatef(headlightX - sin(direction * M_PI / 180.0f) * 0.3f, 0.3f, 
                headlightZ + cos(direction * M_PI / 180.0f) * 0.3f);
    float headlightGlow = 0.8f + sin(time_val * 3.0f) * 0.2f;
    glColor3f(1.0f * headlightGlow, 1.0f * headlightGlow, 0.9f * headlightGlow);
    glutSolidSphere(0.15f, 10, 10);
    glPopMatrix();
    
    // Right headlight
    glPushMatrix();
    glTranslatef(headlightX + sin(direction * M_PI / 180.0f) * 0.3f, 0.3f,
                headlightZ - cos(direction * M_PI / 180.0f) * 0.3f);
    glColor3f(1.0f * headlightGlow, 1.0f * headlightGlow, 0.9f * headlightGlow);
    glutSolidSphere(0.15f, 10, 10);
    glPopMatrix();
    
    // Taillights (back of car)
    float taillightX = x - cos(direction * M_PI / 180.0f) * 1.0f;
    float taillightZ = z - sin(direction * M_PI / 180.0f) * 1.0f;
    
    // Left taillight
    glPushMatrix();
    glTranslatef(taillightX - sin(direction * M_PI / 180.0f) * 0.3f, 0.25f,
                taillightZ + cos(direction * M_PI / 180.0f) * 0.3f);
    float taillightGlow = 0.6f + sin(time_val * 2.0f + 1.0f) * 0.2f;
    glColor3f(1.0f * taillightGlow, 0.1f, 0.1f); // Red taillights
    glutSolidSphere(0.1f, 8, 8);
    glPopMatrix();
    
    // Right taillight
    glPushMatrix();
    glTranslatef(taillightX + sin(direction * M_PI / 180.0f) * 0.3f, 0.25f,
                taillightZ - cos(direction * M_PI / 180.0f) * 0.3f);
    glColor3f(1.0f * taillightGlow, 0.1f, 0.1f);
    glutSolidSphere(0.1f, 8, 8);
    glPopMatrix();
    
    // Underglow lighting (optional futuristic touch)
    glPushMatrix();
    glTranslatef(x, 0.05f, z);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    float underglowIntensity = 0.3f + sin(time_val * 1.5f + x) * 0.2f;
    glColor4f(0.2f * underglowIntensity, 0.8f * underglowIntensity, 
             1.0f * underglowIntensity, 0.6f); // Blue underglow
    glScalef(2.5f, 0.1f, 1.5f);
    glutSolidCube(1.0);
    glDisable(GL_BLEND);
    glPopMatrix();
}

void drawVehicles() {
    // Moving vehicles with different directions
    drawVehicle(vehiclePos - 30.0f, -1.0f, 0.8f, 0.2f, 0.2f, 0.0f); // Moving right
    drawVehicle(vehiclePos - 15.0f, 1.0f, 0.2f, 0.8f, 0.2f, 0.0f);  // Moving right
    drawVehicle(vehiclePos - 45.0f, -1.0f, 0.2f, 0.2f, 0.8f, 0.0f); // Moving right
    
    // Vehicles moving in opposite direction
    drawVehicle(-vehiclePos + 20.0f, 1.0f, 0.8f, 0.8f, 0.2f, 180.0f); // Moving left
    drawVehicle(-vehiclePos + 35.0f, -1.0f, 0.6f, 0.2f, 0.8f, 180.0f); // Moving left
    
    // Stationary vehicles
    drawVehicle(5.0f, -1.0f, 0.6f, 0.6f, 0.6f, 0.0f);
    drawVehicle(-8.0f, 1.0f, 0.4f, 0.4f, 0.7f, 180.0f);
}

void drawStreetLight(float x, float z) {
    // Pole
    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    GLUquadric* quad = gluNewQuadric();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quad, 0.1, 0.1, 6.0, 8, 4);
    gluDeleteQuadric(quad);
    glPopMatrix();
    
    // Light fixture
    glPushMatrix();
    glTranslatef(x, 6.0f, z);
    glColor3f(0.4f, 0.4f, 0.4f);
    glutSolidSphere(0.3f, 10, 10);
    glPopMatrix();
    
    // Bright light glow
    glPushMatrix();
    glTranslatef(x, 5.8f, z);
    float streetGlow = 0.8f + sin(time_val * 0.3f + x * 0.1f) * 0.2f;
    glColor3f(1.0f * streetGlow, 0.9f * streetGlow, 0.6f * streetGlow);
    glutSolidSphere(0.4f, 12, 12);
    glPopMatrix();
    
    // Light beam effect (cone pointing down)
    glPushMatrix();
    glTranslatef(x, 5.5f, z);
    glColor4f(1.0f, 0.9f, 0.6f, 0.1f); // Semi-transparent beam
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    GLUquadric* beamQuad = gluNewQuadric();
    glRotatef(90, 1, 0, 0);
    gluCylinder(beamQuad, 0.0, 2.0, 5.5, 12, 1);
    gluDeleteQuadric(beamQuad);
    
    glDisable(GL_BLEND);
    glPopMatrix();
}

void drawStreetLights() {
    drawStreetLight(-25.0f, 3.5f);
    drawStreetLight(-15.0f, -3.5f);
    drawStreetLight(-5.0f, 3.5f);
    drawStreetLight(5.0f, -3.5f);
    drawStreetLight(15.0f, 3.5f);
    drawStreetLight(25.0f, -3.5f);
}

void drawTree(float x, float z) {
    // Trunk
    glColor3f(0.3f, 0.2f, 0.1f);
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    GLUquadric* quad = gluNewQuadric();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quad, 0.2, 0.15, 3.0, 8, 4);
    gluDeleteQuadric(quad);
    glPopMatrix();
    
    // Leaves (simple sphere)
    glPushMatrix();
    glTranslatef(x, 4.0f, z);
    glColor3f(0.1f, 0.4f, 0.1f);
    glutSolidSphere(1.5f, 12, 12);
    glPopMatrix();
}

void drawTrees() {
    drawTree(-12.0f, 6.0f);
    drawTree(-18.0f, -8.0f);
    drawTree(12.0f, -6.0f);
    drawTree(18.0f, 8.0f);
    drawTree(-3.0f, -15.0f);
    drawTree(7.0f, 16.0f);
}

void drawSky() {
    // Disable lighting for sky elements (they should glow on their own)
    glDisable(GL_LIGHTING);
    
    // Draw Moon
    glPushMatrix();
    glTranslatef(20.0f, 25.0f, -30.0f); // Position moon in the sky
    
    // Moon glow (outer halo)
    glColor4f(0.8f, 0.8f, 1.0f, 0.3f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutSolidSphere(3.0f, 20, 20);
    
    // Moon main body
    glColor3f(0.9f, 0.9f, 1.0f); // Bright white-blue moon
    glutSolidSphere(2.0f, 25, 25);
    
    // Moon craters (darker spots)
    glColor3f(0.7f, 0.7f, 0.8f);
    glPushMatrix();
    glTranslatef(0.5f, 0.3f, 1.9f);
    glutSolidSphere(0.3f, 10, 10);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(-0.7f, -0.5f, 1.8f);
    glutSolidSphere(0.4f, 10, 10);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(0.2f, -0.8f, 1.9f);
    glutSolidSphere(0.2f, 8, 8);
    glPopMatrix();
    
    glDisable(GL_BLEND);
    glPopMatrix();
    
    // Draw Stars
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    
    // Create a field of stars
    // Bright stars
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-35.0f, 30.0f, -40.0f);
    glVertex3f(-25.0f, 35.0f, -45.0f);
    glVertex3f(-15.0f, 32.0f, -42.0f);
    glVertex3f(-5.0f, 38.0f, -48.0f);
    glVertex3f(5.0f, 34.0f, -44.0f);
    glVertex3f(15.0f, 36.0f, -46.0f);
    glVertex3f(25.0f, 31.0f, -41.0f);
    glVertex3f(35.0f, 33.0f, -43.0f);
    
    // Medium brightness stars
    glColor3f(0.8f, 0.8f, 1.0f);
    glVertex3f(-40.0f, 28.0f, -39.0f);
    glVertex3f(-30.0f, 29.0f, -47.0f);
    glVertex3f(-20.0f, 37.0f, -41.0f);
    glVertex3f(-10.0f, 31.0f, -45.0f);
    glVertex3f(0.0f, 39.0f, -43.0f);
    glVertex3f(10.0f, 28.0f, -49.0f);
    glVertex3f(30.0f, 37.0f, -42.0f);
    glVertex3f(40.0f, 35.0f, -47.0f);
    
    // Dimmer stars
    glColor3f(0.6f, 0.6f, 0.8f);
    glVertex3f(-45.0f, 26.0f, -38.0f);
    glVertex3f(-32.0f, 40.0f, -44.0f);
    glVertex3f(-18.0f, 27.0f, -48.0f);
    glVertex3f(-8.0f, 35.0f, -40.0f);
    glVertex3f(3.0f, 29.0f, -46.0f);
    glVertex3f(12.0f, 38.0f, -42.0f);
    glVertex3f(28.0f, 26.0f, -48.0f);
    glVertex3f(38.0f, 39.0f, -45.0f);
    
    // Colored stars (slight tint)
    glColor3f(1.0f, 0.9f, 0.7f); // Yellowish stars
    glVertex3f(-38.0f, 33.0f, -46.0f);
    glVertex3f(-12.0f, 40.0f, -44.0f);
    glVertex3f(8.0f, 27.0f, -47.0f);
    glVertex3f(22.0f, 35.0f, -41.0f);
    
    glColor3f(0.7f, 0.9f, 1.0f); // Bluish stars
    glVertex3f(-28.0f, 38.0f, -43.0f);
    glVertex3f(-2.0f, 26.0f, -49.0f);
    glVertex3f(18.0f, 39.0f, -40.0f);
    glVertex3f(32.0f, 29.0f, -47.0f);
    
    glEnd();
    
    // Draw some larger, brighter "special" stars
    glPointSize(4.0f);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-22.0f, 34.0f, -45.0f);
    glVertex3f(7.0f, 37.0f, -43.0f);
    glVertex3f(26.0f, 32.0f, -48.0f);
    glEnd();
    
    // Draw constellation lines (optional - creates star patterns)
    glLineWidth(1.0f);
    glColor4f(0.5f, 0.5f, 0.7f, 0.6f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glBegin(GL_LINES);
    // Simple constellation pattern
    glVertex3f(-35.0f, 30.0f, -40.0f);
    glVertex3f(-25.0f, 35.0f, -45.0f);
    
    glVertex3f(-25.0f, 35.0f, -45.0f);
    glVertex3f(-15.0f, 32.0f, -42.0f);
    
    glVertex3f(-15.0f, 32.0f, -42.0f);
    glVertex3f(-5.0f, 38.0f, -48.0f);
    
    // Another constellation
    glVertex3f(15.0f, 36.0f, -46.0f);
    glVertex3f(25.0f, 31.0f, -41.0f);
    
    glVertex3f(25.0f, 31.0f, -41.0f);
    glVertex3f(35.0f, 33.0f, -43.0f);
    glEnd();
    
    glDisable(GL_BLEND);
    glPointSize(1.0f); // Reset point size
    glLineWidth(1.0f); // Reset line width
    
    // Re-enable lighting for other objects
    glEnable(GL_LIGHTING);
}

void setupLighting() {
    // Moonlight (directional)
    glEnable(GL_LIGHT0);
    GLfloat moonDir[] = {0.3f, -5.0f, 0.2f, 0.0f};
    GLfloat moonColor[] = {0.3f, 0.3f, 0.5f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, moonDir);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, moonColor);
    glLightfv(GL_LIGHT0, GL_SPECULAR, moonColor);
    
    // Street lights with enhanced brightness
    glEnable(GL_LIGHT1);
    GLfloat streetPos1[] = {-15.0f, 6.0f, -3.5f, 1.0f};
    GLfloat streetColor[] = {1.5f, 1.3f, 0.8f, 1.0f}; // Brighter street light
    glLightfv(GL_LIGHT1, GL_POSITION, streetPos1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, streetColor);
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);
    
    glEnable(GL_LIGHT2);
    GLfloat streetPos2[] = {5.0f, 6.0f, -3.5f, 1.0f};
    glLightfv(GL_LIGHT2, GL_POSITION, streetPos2);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, streetColor);
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.01f);
    
    glEnable(GL_LIGHT3);
    GLfloat streetPos3[] = {25.0f, 6.0f, 3.5f, 1.0f};
    glLightfv(GL_LIGHT3, GL_POSITION, streetPos3);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, streetColor);
    glLightf(GL_LIGHT3, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT3, GL_QUADRATIC_ATTENUATION, 0.01f);
    
    // Enhanced building lighting - Multiple building lights
    glEnable(GL_LIGHT4);
    GLfloat buildingPos1[] = {-10.0f, 15.0f, 15.0f, 1.0f};
    GLfloat buildingColor[] = {0.6f, 0.8f, 1.2f, 1.0f}; // Enhanced blue building light
    glLightfv(GL_LIGHT4, GL_POSITION, buildingPos1);
    glLightfv(GL_LIGHT4, GL_DIFFUSE, buildingColor);
    glLightf(GL_LIGHT4, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT4, GL_LINEAR_ATTENUATION, 0.02f);
    glLightf(GL_LIGHT4, GL_QUADRATIC_ATTENUATION, 0.001f);
    
    // Second building light source
    glEnable(GL_LIGHT5);
    GLfloat buildingPos2[] = {15.0f, 20.0f, 13.0f, 1.0f};
    GLfloat buildingColor2[] = {1.0f, 0.6f, 0.3f, 1.0f}; // Orange building light
    glLightfv(GL_LIGHT5, GL_POSITION, buildingPos2);
    glLightfv(GL_LIGHT5, GL_DIFFUSE, buildingColor2);
    glLightf(GL_LIGHT5, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT5, GL_LINEAR_ATTENUATION, 0.02f);
    glLightf(GL_LIGHT5, GL_QUADRATIC_ATTENUATION, 0.001f);
    
    // Vehicle headlight 1 (dynamic - follows moving vehicle)
    // glEnable(GL_LIGHT6);
    // GLfloat vehicleHeadlight1[] = {vehiclePos - 30.0f + 1.0f, 0.5f, -1.0f, 1.0f};
    // GLfloat headlightColor[] = {2.0f, 2.0f, 1.8f, 1.0f}; // Bright white headlight
    // glLightfv(GL_LIGHT6, GL_POSITION, vehicleHeadlight1);
    // glLightfv(GL_LIGHT6, GL_DIFFUSE, headlightColor);
    // glLightfv(GL_LIGHT6, GL_SPECULAR, headlightColor);
    
    // Spotlight properties for headlight
    GLfloat spotDirection1[] = {1.0f, 0.0f, 0.0f}; // Point forward
    glLightfv(GL_LIGHT6, GL_SPOT_DIRECTION, spotDirection1);
    glLightf(GL_LIGHT6, GL_SPOT_CUTOFF, 45.0f); // 45 degree cone
    glLightf(GL_LIGHT6, GL_SPOT_EXPONENT, 10.0f); // Focus
    
    glLightf(GL_LIGHT6, GL_CONSTANT_ATTENUATION, 0.5f);
    glLightf(GL_LIGHT6, GL_LINEAR_ATTENUATION, 0.1f);
    glLightf(GL_LIGHT6, GL_QUADRATIC_ATTENUATION, 0.02f);
    
    // Vehicle headlight 2 (another moving vehicle)
    // glEnable(GL_LIGHT7);
    // GLfloat vehicleHeadlight2[] = {vehiclePos - 15.0f + 1.0f, 0.5f, 1.0f, 1.0f};
    // glLightfv(GL_LIGHT7, GL_POSITION, vehicleHeadlight2);
    // glLightfv(GL_LIGHT7, GL_DIFFUSE, headlightColor);
    // glLightfv(GL_LIGHT7, GL_SPECULAR, headlightColor);
    
    GLfloat spotDirection2[] = {1.0f, 0.0f, 0.0f};
    glLightfv(GL_LIGHT7, GL_SPOT_DIRECTION, spotDirection2);
    glLightf(GL_LIGHT7, GL_SPOT_CUTOFF, 45.0f);
    glLightf(GL_LIGHT7, GL_SPOT_EXPONENT, 10.0f);
    
    glLightf(GL_LIGHT7, GL_CONSTANT_ATTENUATION, 0.5f);
    glLightf(GL_LIGHT7, GL_LINEAR_ATTENUATION, 0.1f);
    glLightf(GL_LIGHT7, GL_QUADRATIC_ATTENUATION, 0.02f);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 800.0/600.0, 0.1, 100.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Camera positioning
    glTranslatef(-cameraPosX, -cameraPosY, -cameraDistance - cameraPosZ);
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);
    
    setupLighting();
    
    // Draw scene
    drawGround();
    drawBuildings();
    drawVehicles();
    drawStreetLights();
    drawTrees();
    drawSky();
    glutSwapBuffers();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)width/height, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    float moveSpeed = 1.0f;
    float rotateSpeed = 5.0f;
    
    switch(key) {
        case 27: exit(0); break;
        
        case 'w': case 'W': cameraDistance -= 1.0f; if(cameraDistance < 5.0f) cameraDistance = 5.0f; break;
        case 's': case 'S': cameraDistance += 1.0f; if(cameraDistance > 50.0f) cameraDistance = 50.0f; break;
        case 'a': case 'A': cameraPosX -= moveSpeed; break;
        case 'd': case 'D': cameraPosX += moveSpeed; break;
        case 'q': case 'Q': cameraPosY += moveSpeed; break;
        case 'e': case 'E': cameraPosY -= moveSpeed; break;
        case 'z': case 'Z': cameraPosZ -= moveSpeed; break;
        case 'c': case 'C': cameraPosZ += moveSpeed; break;
        
        case 'i': case 'I': cameraAngleX -= rotateSpeed; if(cameraAngleX < -90.0f) cameraAngleX = -90.0f; break;
        case 'k': case 'K': cameraAngleX += rotateSpeed; if(cameraAngleX > 90.0f) cameraAngleX = 90.0f; break;
        case 'j': case 'J': cameraAngleY -= rotateSpeed; break;
        case 'l': case 'L': cameraAngleY += rotateSpeed; break;
        
        case 'r': case 'R':
            cameraAngleX = -20.0f; cameraAngleY = 45.0f; cameraDistance = 25.0f;
            cameraPosX = 0.0f; cameraPosY = 5.0f; cameraPosZ = 0.0f;
            break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if(button == GLUT_LEFT_BUTTON) {
        if(state == GLUT_DOWN) {
            mousePressed = true;
            lastMouseX = x; lastMouseY = y;
        } else {
            mousePressed = false;
        }
    }
}

void mouseMotion(int x, int y) {
    if(mousePressed) {
        cameraAngleY += (x - lastMouseX) * 0.5f;
        cameraAngleX += (y - lastMouseY) * 0.5f;
        if(cameraAngleX > 90.0f) cameraAngleX = 90.0f;
        if(cameraAngleX < -90.0f) cameraAngleX = -90.0f;
        lastMouseX = x; lastMouseY = y;
        glutPostRedisplay();
    }
}

void timer(int value) {
    time_val += 0.1f;
    vehiclePos += 0.5f;
    if(vehiclePos > 60.0f) vehiclePos = -30.0f;
    
    glutPostRedisplay();
    glutTimerFunc(50, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Enhanced Futuristic Night City");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(0, timer, 0);
    
    printf("=== ENHANCED FUTURISTIC NIGHT CITY ===\n");
    printf("WASD: Move camera | QE: Up/Down | ZC: Forward/Back\n");
    printf("IJKL: Rotate camera | Mouse: Click-drag rotate\n");
    printf("R: Reset camera | ESC: Exit\n");
    printf("\nNew Features:\n");
    printf("- Dynamic vehicle headlights and taillights\n");
    printf("- Enhanced building facade lighting\n");
    printf("- Vehicle underglow effects\n");
    printf("- Multiple building light sources\n");
    printf("- Improved lighting system\n");
    
    glutMainLoop();
    return 0;
}