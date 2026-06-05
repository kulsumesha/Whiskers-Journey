#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.14159265358979323846

// ANIMATION VARIABLES
bool eyesOpen = true;
GLfloat blinkTimer = 0.0f;
// Spaceship movement
GLfloat shipOffsetX = 0.0f;   // spaceship moves left
GLfloat shipOffsetY = 0.0f;   // spaceship moves down
GLfloat shipScale = 1.0f;     // spaceship grows as it approaches
GLfloat shipSpeed = 2.0f;     // movement speed
bool shipLanded = false;       // has it landed or not

// Saturn ring rotation
GLfloat ringAngle = 0.0f;     // ring rotation angle

// Star twinkling
GLfloat starBrightness = 1.0f;  // sparkly star brightness
bool starGrowing = false;        // twinkling direction




void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1200.0, 0.0, 800.0); // Our coordinate space
}

// SATURN RING ROTATION - uses glutIdleFunc
void idle() {
    ringAngle += 0.2f;         // rotate ring continuously
    if(ringAngle > 360.0f)
        ringAngle = 0.0f;
    glutPostRedisplay();       // redraw screen
}

// SPACESHIP MOVEMENT - uses glutTimerFunc
void moveShip(int value) {
    if(!shipLanded) {
        shipOffsetX -= shipSpeed * 0.3f;
        shipOffsetY -= shipSpeed * 0.8f;

        // stop when it reaches moon surface
        if(shipOffsetY <= -390.0f) {
            shipOffsetY = -390.0f;
            shipLanded = true;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, moveShip, 0);
}
// STAR TWINKLING - uses glutTimerFunc
void twinkleStars(int value) {
    if(starGrowing) {
        starBrightness += 0.05f;
        if(starBrightness >= 1.0f) starGrowing = false;
    } else {
        starBrightness -= 0.05f;
        if(starBrightness <= 0.3f) starGrowing = true;
    }
    glutPostRedisplay();
    glutTimerFunc(80, twinkleStars, 0); // call every 80ms
}

// KEYBOARD - speed up spaceship
void keyboard(unsigned char key, int x, int y) {
    if(key == 'f' || key == 'F') {  // press F for fast
        shipSpeed = 6.0f;
    }
    if(key == 's' || key == 'S') {  // press S for slow
        shipSpeed = 2.0f;
    }
    glutPostRedisplay();
}

// SPECIAL KEYS - arrow keys
void specialKeys(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_UP:
            if(shipOffsetY < 0.0f)
                shipOffsetY += 10.0f;
            break;
        case GLUT_KEY_DOWN:
            if(shipOffsetY > -390.0f)
                shipOffsetY -= 10.0f;
            break;
        case GLUT_KEY_LEFT:
            if(shipOffsetX > -350.0f)
                shipOffsetX -= 10.0f;
            break;
        case GLUT_KEY_RIGHT:
            if(shipOffsetX < 600.0f)
                shipOffsetX += 10.0f;
            break;
    }
    glutPostRedisplay();
}
// MOUSE CLICK - trigger landing text
bool showLandedText = false;
void mouse(int button, int state, int x, int y) {
    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if(shipLanded) showLandedText = true;
    }
    glutPostRedisplay();
}


void blinkEyes(int value) {
    if(eyesOpen) {
        eyesOpen = false;  // close eyes
        glutTimerFunc(200, blinkEyes, 0);  // stay closed 200ms
    } else {
        eyesOpen = true;   // open eyes
        glutTimerFunc(3000, blinkEyes, 0); // stay open 3 seconds
    }
    glutPostRedisplay();
}



void display() {
    glClearColor(0.086f, 0.0f, 0.18f, 1.0f); // default white screen, change it according to your scene
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND); //color stripe
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); //colorstripe

    // DOT STARS
glColor3f(1.0f, 1.0f, 1.0f); // white

// Small stars
glPointSize(2.0f);
glBegin(GL_POINTS);
    // Original stars
    glVertex2f(50, 750);   glVertex2f(120, 700);  glVertex2f(200, 780);
    glVertex2f(300, 760);  glVertex2f(450, 790);  glVertex2f(600, 770);
    glVertex2f(750, 750);  glVertex2f(900, 780);  glVertex2f(1050, 760);
    glVertex2f(1150, 740); glVertex2f(80, 650);   glVertex2f(250, 680);
    glVertex2f(400, 660);  glVertex2f(550, 640);  glVertex2f(700, 670);
    glVertex2f(850, 650);  glVertex2f(1000, 640); glVertex2f(1100, 660);
    glVertex2f(150, 550);  glVertex2f(350, 580);  glVertex2f(500, 560);
    glVertex2f(650, 540);  glVertex2f(800, 570);  glVertex2f(950, 550);
    glVertex2f(30, 450);   glVertex2f(100, 400);  glVertex2f(50, 300);
    glVertex2f(80, 200);   glVertex2f(1100, 400); glVertex2f(1150, 300);
    glVertex2f(1050, 200); glVertex2f(1180, 450); glVertex2f(200, 350);
    glVertex2f(180, 250);  glVertex2f(1000, 350); glVertex2f(950, 250);
    glVertex2f(300, 200);  glVertex2f(400, 150);  glVertex2f(700, 180);
    glVertex2f(850, 200);  glVertex2f(600, 100);  glVertex2f(500, 50);

    // Row 750-800 (top band fill)
    glVertex2f(170, 795);  glVertex2f(330, 775);  glVertex2f(520, 755);
    glVertex2f(670, 790);  glVertex2f(820, 760);  glVertex2f(970, 785);
    glVertex2f(1080, 755); glVertex2f(1190, 770); glVertex2f(10,  765);
    glVertex2f(260, 745);  glVertex2f(710, 745);  glVertex2f(1130, 795);

    // Row 680-740
    glVertex2f(35,  720);  glVertex2f(190, 710);  glVertex2f(375, 730);
    glVertex2f(480, 695);  glVertex2f(630, 715);  glVertex2f(775, 700);
    glVertex2f(920, 725);  glVertex2f(1020, 710); glVertex2f(1160, 695);
    glVertex2f(140, 685);  glVertex2f(310, 690);  glVertex2f(580, 735);

    // Row 600-670
    glVertex2f(60,  620);  glVertex2f(210, 605);  glVertex2f(360, 635);
    glVertex2f(510, 615);  glVertex2f(660, 600);  glVertex2f(760, 625);
    glVertex2f(910, 610);  glVertex2f(1060, 630); glVertex2f(1140, 615);
    glVertex2f(20,  660);  glVertex2f(440, 655);  glVertex2f(1190, 645);

    // Row 520-590
    glVertex2f(90,  585);  glVertex2f(275, 570);  glVertex2f(425, 590);
    glVertex2f(575, 525);  glVertex2f(725, 545);  glVertex2f(875, 535);
    glVertex2f(1025, 580); glVertex2f(1120, 525); glVertex2f(1185, 560);
    glVertex2f(45,  530);  glVertex2f(320, 510);  glVertex2f(620, 515);

    // Row 450-510
    glVertex2f(155, 500);  glVertex2f(390, 485);  glVertex2f(540, 470);
    glVertex2f(690, 495);  glVertex2f(840, 505);  glVertex2f(990, 475);
    glVertex2f(1070, 490); glVertex2f(1195, 505); glVertex2f(115, 460);
    glVertex2f(460, 455);  glVertex2f(755, 465);  glVertex2f(905, 450);

    // Row 350-440
    glVertex2f(25,  430);  glVertex2f(165, 415);  glVertex2f(285, 440);
    glVertex2f(430, 395);  glVertex2f(580, 410);  glVertex2f(735, 425);
    glVertex2f(880, 405);  glVertex2f(1035, 415); glVertex2f(1165, 435);
    glVertex2f(240, 365);  glVertex2f(480, 380);  glVertex2f(1085, 370);

    // Row 250-340
    glVertex2f(55,  340);  glVertex2f(130, 325);  glVertex2f(320, 310);
    glVertex2f(470, 330);  glVertex2f(620, 280);  glVertex2f(770, 315);
    glVertex2f(830, 270);  glVertex2f(1010, 305); glVertex2f(1130, 330);
    glVertex2f(385, 255);  glVertex2f(680, 260);  glVertex2f(1190, 280);

    // Row 150-240
    glVertex2f(15,  230);  glVertex2f(110, 165);  glVertex2f(260, 220);
    glVertex2f(340, 175);  glVertex2f(530, 195);  glVertex2f(660, 215);
    glVertex2f(790, 155);  glVertex2f(920, 185);  glVertex2f(1040, 225);
    glVertex2f(1175, 165); glVertex2f(440, 210);  glVertex2f(1090, 155);

    // Row 50-140 (bottom band fill)
    glVertex2f(70,  130);  glVertex2f(220, 115);  glVertex2f(370, 140);
    glVertex2f(450, 90);   glVertex2f(555, 125);  glVertex2f(720, 105);
    glVertex2f(810, 135);  glVertex2f(975, 120);  glVertex2f(1110, 80);
    glVertex2f(1170, 110); glVertex2f(160, 70);   glVertex2f(640, 60);

glEnd();

// Medium stars
glPointSize(4.0f);
glBegin(GL_POINTS);
    // Original
    glVertex2f(170, 730);  glVertex2f(380, 710);  glVertex2f(620, 740);
    glVertex2f(820, 720);  glVertex2f(1020, 730); glVertex2f(280, 600);
    glVertex2f(480, 620);  glVertex2f(720, 600);  glVertex2f(920, 610);

    // New additions (~40 more, spread naturally)
    glVertex2f(60,  770);  glVertex2f(950, 755);  glVertex2f(1140, 720);
    glVertex2f(340, 670);  glVertex2f(580, 655);  glVertex2f(800, 680);
    glVertex2f(1080, 660); glVertex2f(130, 540);  glVertex2f(420, 560);
    glVertex2f(670, 545);  glVertex2f(870, 530);  glVertex2f(1100, 550);
    glVertex2f(45,  460);  glVertex2f(260, 490);  glVertex2f(510, 470);
    glVertex2f(760, 445);  glVertex2f(1010, 480); glVertex2f(1170, 460);
    glVertex2f(190, 370);  glVertex2f(440, 390);  glVertex2f(690, 360);
    glVertex2f(910, 380);  glVertex2f(1090, 350); glVertex2f(90,  280);
    glVertex2f(350, 260);  glVertex2f(600, 300);  glVertex2f(820, 270);
    glVertex2f(1050, 290); glVertex2f(200, 170);  glVertex2f(470, 190);
    glVertex2f(700, 155);  glVertex2f(960, 175);  glVertex2f(1160, 200);
    glVertex2f(110, 90);   glVertex2f(390, 110);  glVertex2f(640, 80);
    glVertex2f(880, 100);  glVertex2f(1130, 120); glVertex2f(1190, 340);
glEnd();

// Large stars
glPointSize(6.0f);
glBegin(GL_POINTS);
    // Original
    glVertex2f(100, 720);  glVertex2f(500, 700);  glVertex2f(900, 710);
    glVertex2f(320, 640);  glVertex2f(750, 630);

    // New additions (~20 more, sparse)
    glVertex2f(1100, 680); glVertex2f(220, 550);  glVertex2f(680, 520);
    glVertex2f(1000, 540); glVertex2f(80,  420);  glVertex2f(450, 440);
    glVertex2f(850, 400);  glVertex2f(1160, 370); glVertex2f(300, 300);
    glVertex2f(620, 280);  glVertex2f(970, 320);  glVertex2f(150, 190);
    glVertex2f(530, 160);  glVertex2f(820, 210);  glVertex2f(1080, 170);
    glVertex2f(380, 90);   glVertex2f(710, 70);   glVertex2f(1190, 250);
    glVertex2f(40,  260);  glVertex2f(1050, 80);
glEnd();



// SPARKLY STARS - scattered naturally
glColor3f(starBrightness, starBrightness * 0.95f, starBrightness * 0.8f);

// Star 1 - LARGE - top center
glBegin(GL_POLYGON);
    glVertex2f(494, 725);  glVertex2f(500, 735);
    glVertex2f(506, 725);  glVertex2f(518, 720);
    glVertex2f(506, 715);  glVertex2f(500, 705);
    glVertex2f(494, 715);  glVertex2f(482, 720);
glEnd();

// Star 2 - MEDIUM - top center right
glBegin(GL_POLYGON);
    glVertex2f(696, 763);  glVertex2f(700, 770);
    glVertex2f(704, 763);  glVertex2f(712, 760);
    glVertex2f(704, 757);  glVertex2f(700, 750);
    glVertex2f(696, 757);  glVertex2f(688, 760);
glEnd();

// Star 3 - MEDIUM - left side upper
glBegin(GL_POLYGON);
    glVertex2f(246, 683);  glVertex2f(250, 690);
    glVertex2f(254, 683);  glVertex2f(262, 680);
    glVertex2f(254, 677);  glVertex2f(250, 670);
    glVertex2f(246, 677);  glVertex2f(238, 680);
glEnd();

// Star 4 - LARGE - right side upper
glBegin(GL_POLYGON);
    glVertex2f(874, 655);  glVertex2f(880, 665);
    glVertex2f(886, 655);  glVertex2f(898, 650);
    glVertex2f(886, 645);  glVertex2f(880, 635);
    glVertex2f(874, 645);  glVertex2f(862, 650);
glEnd();

// Star 5 - LARGE - center top
glBegin(GL_POLYGON);
    glVertex2f(574, 615);  glVertex2f(580, 625);
    glVertex2f(586, 615);  glVertex2f(598, 610);
    glVertex2f(586, 605);  glVertex2f(580, 595);
    glVertex2f(574, 605);  glVertex2f(562, 610);
glEnd();

// Star 6 - MEDIUM - left center
glBegin(GL_POLYGON);
    glVertex2f(146, 503);  glVertex2f(150, 510);
    glVertex2f(154, 503);  glVertex2f(162, 500);
    glVertex2f(154, 497);  glVertex2f(150, 490);
    glVertex2f(146, 497);  glVertex2f(138, 500);
glEnd();

// Star 7 - LARGE - right center
glBegin(GL_POLYGON);
    glVertex2f(1024, 475); glVertex2f(1030, 485);
    glVertex2f(1036, 475); glVertex2f(1048, 470);
    glVertex2f(1036, 465); glVertex2f(1030, 455);
    glVertex2f(1024, 465); glVertex2f(1012, 470);
glEnd();

// Star 8 - MEDIUM - center above moon edge
glBegin(GL_POLYGON);
    glVertex2f(796, 363);  glVertex2f(800, 370);
    glVertex2f(804, 363);  glVertex2f(812, 360);
    glVertex2f(804, 357);  glVertex2f(800, 350);
    glVertex2f(796, 357);  glVertex2f(788, 360);
glEnd();

// Star 9 - MEDIUM - left lower
glBegin(GL_POLYGON);
    glVertex2f(296, 283);  glVertex2f(300, 290);
    glVertex2f(304, 283);  glVertex2f(312, 280);
    glVertex2f(304, 277);  glVertex2f(300, 270);
    glVertex2f(296, 277);  glVertex2f(288, 280);
glEnd();

// Star 10 - LARGE - right lower
glBegin(GL_POLYGON);
    glVertex2f(1074, 255); glVertex2f(1080, 265);
    glVertex2f(1086, 255); glVertex2f(1098, 250);
    glVertex2f(1086, 245); glVertex2f(1080, 235);
    glVertex2f(1074, 245); glVertex2f(1062, 250);
glEnd();


// AURORA STREAKS
// Left aurora band - bottom left to top center
// Stripe 1 - Pink
glColor4f(1.0f, 0.2f, 0.6f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  200);
    glVertex2f(-50,  250);
    glVertex2f( 450, 850);
    glVertex2f( 400, 850);
glEnd();

// Stripe 2 - Green
glColor4f(0.0f, 0.8f, 0.4f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  250);
    glVertex2f(-50,  300);
    glVertex2f( 500, 850);
    glVertex2f( 450, 850);
glEnd();

// Stripe 3 - Purple
glColor4f(0.6f, 0.0f, 0.8f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  300);
    glVertex2f(-50,  350);
    glVertex2f( 550, 850);
    glVertex2f( 500, 850);
glEnd();

// Stripe 4 - Light blue
glColor4f(0.4f, 0.8f, 1.0f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  350);
    glVertex2f(-50,  400);
    glVertex2f( 600, 850);
    glVertex2f( 550, 850);
glEnd();

// Stripe 5 - White
glColor4f(1.0f, 1.0f, 1.0f, 0.15f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  400);
    glVertex2f(-50,  450);
    glVertex2f( 650, 850);
    glVertex2f( 600, 850);
glEnd();

// Stripe 6 - Pink again
glColor4f(1.0f, 0.2f, 0.6f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f(-50,  450);
    glVertex2f(-50,  500);
    glVertex2f( 700, 850);
    glVertex2f( 650, 850);
glEnd();

// Right aurora band - top right to bottom center
// Stripe 1 - Purple
glColor4f(0.6f, 0.0f, 0.8f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f( 700, -50);
    glVertex2f( 750, -50);
    glVertex2f(1250, 550);
    glVertex2f(1250, 500);
glEnd();

// Stripe 2 - Green
glColor4f(0.0f, 0.8f, 0.4f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f( 750, -50);
    glVertex2f( 800, -50);
    glVertex2f(1250, 600);
    glVertex2f(1250, 550);
glEnd();

// Stripe 3 - Pink
glColor4f(1.0f, 0.2f, 0.6f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f( 800, -50);
    glVertex2f( 850, -50);
    glVertex2f(1250, 650);
    glVertex2f(1250, 600);
glEnd();

// Stripe 4 - Light blue
glColor4f(0.4f, 0.8f, 1.0f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f( 850, -50);
    glVertex2f( 900, -50);
    glVertex2f(1250, 700);
    glVertex2f(1250, 650);
glEnd();

// Stripe 5 - White
glColor4f(1.0f, 1.0f, 1.0f, 0.15f);
glBegin(GL_POLYGON);
    glVertex2f( 900, -50);
    glVertex2f( 950, -50);
    glVertex2f(1250, 750);
    glVertex2f(1250, 700);
glEnd();

// Stripe 6 - Purple again
glColor4f(0.6f, 0.0f, 0.8f, 0.3f);
glBegin(GL_POLYGON);
    glVertex2f( 950,  -50);
    glVertex2f(1000,  -50);
    glVertex2f(1250,  800);
    glVertex2f(1250,  750);
glEnd();

// EARTH - atmosphere glow
glColor4f(0.4f, 0.8f, 1.0f, 0.15f); // light blue transparent
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(260.0f, 590.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            240.0f + (155.0f * cos(i * 2.0f * PI / 100)),
            590.0f + (155.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// EARTH - base ocean circle
int earthPoints = 100;
GLfloat earthX = 240.0f;
GLfloat earthY = 590.0f;
GLfloat earthRadius = 145.0f;
GLfloat twicePi = 2.0f * PI;

glColor3f(0.0f, 0.5f, 0.7f); // deep ocean blue
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(earthX, earthY);
    for(int i = 0; i <= earthPoints; i++) {
        glVertex2f(
            earthX + (earthRadius * cos(i * twicePi / earthPoints)),
            earthY + (earthRadius * sin(i * twicePi / earthPoints))
        );
    }
glEnd();



// EUROPE + ASIA - your manual coordinates
glColor3f(0.0f, 0.75f, 0.25f); // vibrant green
glBegin(GL_POLYGON);
    glVertex2f(241, 679); // 6.4, 10.1
    glVertex2f(257, 683); // 7.3, 10.3
    glVertex2f(275, 666); // 8.4, 9.5
    glVertex2f(288, 679); // 9.1, 10.1
    glVertex2f(329, 685); // 11.5, 10.4
    glVertex2f(347, 670); // 12.5, 9.7
    glVertex2f(361, 646); // 13.3, 8.6
    glVertex2f(348, 644); // 12.6, 8.5
    glVertex2f(347, 620); // 12.5, 7.4
    glVertex2f(347, 575); // 12.5, 5.3
    glVertex2f(326, 577); // 11.3, 5.4
    glVertex2f(328, 564); // 11.4, 4.8
    glVertex2f(307, 551); // 10.2, 4.2
    glVertex2f(295, 571); // 9.5, 5.1
    glVertex2f(286, 547); // 9, 4
    glVertex2f(274, 558); // 8.3, 4.5
    glVertex2f(272, 579); // 8.2, 5.5
    glVertex2f(258, 603); // 7.4, 6.6
    glVertex2f(257, 640); // 7.3, 8.3
    glVertex2f(244, 620); // 6.6, 7.4
    glVertex2f(234, 646); // 6, 8.6
    glVertex2f(218, 616); // 5.1, 7.2
    glVertex2f(210, 631); // 4.6, 7.9
    glVertex2f(194, 625); // 3.7, 7.6
    glVertex2f(185, 644); // 3.2, 8.5
    glVertex2f(213, 659); // 4.8, 9.2
    glVertex2f(222, 651); // 5.3, 8.8
    glVertex2f(236, 646); // 6.1, 8.6
    glVertex2f(244, 651); // 6.6, 8.8
glEnd();

// AUSTRALIA
glColor3f(0.1f, 0.8f, 0.3f); // bright green
glBegin(GL_POLYGON);
    glVertex2f(324, 538); // 11.2, 3.6
    glVertex2f(352, 544); // 12.8, 3.9
    glVertex2f(362, 512); // 13.4, 2.4
    glVertex2f(347, 499); // 12.5, 1.8
    glVertex2f(324, 484); // 11.2, 1.1
    glVertex2f(307, 486); // 10.2, 1.2
    glVertex2f(309, 514); // 10.3, 2.5
glEnd();

// AFRICA
glColor3f(0.0f, 0.7f, 0.2f); // deep green
glBegin(GL_POLYGON);
    glVertex2f(187, 614); // 3.3, 7.1
    glVertex2f(215, 614); // 4.9, 7.1
    glVertex2f(234, 601); // 6, 6.5
    glVertex2f(244, 577); // 6.6, 5.4
    glVertex2f(246, 568); // 6.7, 5
    glVertex2f(258, 547); // 7.4, 4
    glVertex2f(274, 558); // 8.3, 4.5
    glVertex2f(213, 495); // 4.8, 1.6
    glVertex2f(211, 510); // 4.7, 2.3
    glVertex2f(204, 503); // 4.3, 2
    glVertex2f(203, 525); // 4.2, 3
    glVertex2f(204, 547); // 4.3, 4
    glVertex2f(203, 558); // 4.2, 4.5
    glVertex2f(185, 581); // 3.2, 5.6
glEnd();

// NORTH AMERICA
glColor3f(0.2f, 0.85f, 0.1f); // lime green
glBegin(GL_POLYGON);
    glVertex2f(133, 685); // 0.2, 10.4
    glVertex2f(147, 679); // 1, 10.1
    glVertex2f(161, 672); // 1.8, 9.8
    glVertex2f(163, 685); // 1.9, 10.4
    glVertex2f(175, 683); // 2.6, 10.3
    glVertex2f(196, 685); // 3.8, 10.4
    glVertex2f(175, 664); // 2.6, 9.4
    glVertex2f(165, 612); // 2, 7
    glVertex2f(154, 581); // 1.4, 5.6
    glVertex2f(133, 590); // 0.2, 6
    glVertex2f(135, 633); // 0.3, 8
    glVertex2f(137, 670); // 0.4, 9.7
glEnd();

// SOUTH AMERICA
glColor3f(0.0f, 0.9f, 0.2f); // vibrant green
glBegin(GL_POLYGON);
    glVertex2f(142, 568); // 0.7, 5
    glVertex2f(172, 586); // 2.4, 5.8
    glVertex2f(178, 555); // 2.8, 4.4
    glVertex2f(170, 527); // 2.3, 3.1
    glVertex2f(154, 492); // 1.4, 1.5
    glVertex2f(144, 503); // 0.8, 2
    glVertex2f(140, 547); // 0.6, 4
    glVertex2f(137, 551); // 0.4, 4.2
glEnd();

// DENMARK/SMALL PIECE
glColor3f(0.1f, 0.75f, 0.35f); // medium green
glBegin(GL_POLYGON);
    glVertex2f(211, 668); // 4.7, 9.6
    glVertex2f(218, 677); // 5.1, 10
    glVertex2f(218, 681); // 5.1, 10.2
    glVertex2f(227, 681); // 5.6, 10.2
    glVertex2f(229, 672); // 5.7, 9.8
    glVertex2f(222, 651); // 5.3, 8.8
    glVertex2f(220, 666); // 5.2, 9.5
glEnd();

// SATURN - atmospheric glow (stays fixed)
glColor4f(1.0f, 0.5f, 0.2f, 0.1f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(950.0f, 680.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            950.0f + (100.0f * cos(i * 2.0f * PI / 100)),
            680.0f + (100.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// SATURN - back ring (ROTATES)
glPushMatrix();
glTranslatef(950.0f, 680.0f, 0.0f);  // move to Saturn center
glRotatef(ringAngle, 0.0f, 0.0f, 1.0f); // rotate ring

// back ring outer
glColor4f(0.8f, 0.6f, 0.75f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for(int i = 0; i <= 100; i++) {
        GLfloat angle = i * 2.0f * PI / 100;
        GLfloat rx = 140.0f * cos(angle);
        GLfloat ry = 22.0f  * sin(angle);
        GLfloat tilt = rx * 0.2f;
        glVertex2f(rx, ry + tilt);
    }
glEnd();

// back ring inner
glColor4f(0.6f, 0.4f, 0.6f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for(int i = 0; i <= 100; i++) {
        GLfloat angle = i * 2.0f * PI / 100;
        GLfloat rx = 115.0f * cos(angle);
        GLfloat ry = 18.0f  * sin(angle);
        GLfloat tilt = rx * 0.2f;
        glVertex2f(rx, ry + tilt);
    }
glEnd();
glPopMatrix();

// SATURN - planet body (stays fixed)
glColor3f(0.95f, 0.6f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(950.0f, 680.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            950.0f + (80.0f * cos(i * 2.0f * PI / 100)),
            680.0f + (80.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// SATURN - warm highlight
glColor4f(1.0f, 0.75f, 0.4f, 0.4f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(950.0f, 680.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            940.0f + (60.0f * cos(i * 2.0f * PI / 100)),
            690.0f + (60.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// SATURN - front ring (ROTATES)
glPushMatrix();
glTranslatef(950.0f, 680.0f, 0.0f);
glRotatef(ringAngle, 0.0f, 0.0f, 1.0f);

// front ring outer
glColor4f(0.8f, 0.6f, 0.75f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for(int i = 100; i <= 200; i++) {
        GLfloat angle = i * 2.0f * PI / 100;
        GLfloat rx = 140.0f * cos(angle);
        GLfloat ry = 22.0f  * sin(angle);
        GLfloat tilt = rx * 0.2f;
        glVertex2f(rx, ry + tilt);
    }
glEnd();

// front ring inner
glColor4f(0.6f, 0.4f, 0.6f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for(int i = 100; i <= 200; i++) {
        GLfloat angle = i * 2.0f * PI / 100;
        GLfloat rx = 115.0f * cos(angle);
        GLfloat ry = 18.0f  * sin(angle);
        GLfloat tilt = rx * 0.2f;
        glVertex2f(rx, ry + tilt);
    }
glEnd();
glPopMatrix();







// MOON SURFACE - base layer
int moonPoints = 100;
GLfloat moonX = 600.0f;       // center X - middle of screen
GLfloat moonY = -520.0f;      // pushed well below screen
GLfloat moonRadiusX = 1000.0f;// wide enough to cover full screen width
GLfloat moonRadiusY = 700.0f; // tall enough so top edge reaches ~Y=100
//GLfloat twicePi = 2.0f * PI;

// Base moon - light gray
glColor3f(0.75f, 0.75f, 0.75f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(moonX, moonY);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            moonX + (moonRadiusX * cos(i * twicePi / moonPoints)),
            moonY + (moonRadiusY * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// CRATER 1 - large, left
// Outer ellipse - slightly lighter for rim effect
glColor3f(0.68f, 0.68f, 0.68f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(200.0f, 55.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            200.0f + (70.0f * cos(i * twicePi / moonPoints)),
            55.0f  + (45.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();
// Inner ellipse - darker for dip effect
glColor3f(0.55f, 0.55f, 0.55f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(200.0f, 50.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            200.0f + (45.0f * cos(i * twicePi / moonPoints)),
            50.0f  + (28.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// CRATER 2 - medium, center left
// Outer
glColor3f(0.68f, 0.68f, 0.68f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(480.0f, 45.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            480.0f + (50.0f * cos(i * twicePi / moonPoints)),
            45.0f  + (32.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();
// Inner
glColor3f(0.55f, 0.55f, 0.55f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(480.0f, 42.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            480.0f + (32.0f * cos(i * twicePi / moonPoints)),
            42.0f  + (20.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// CRATER 3 - small, center
// Outer
glColor3f(0.68f, 0.68f, 0.68f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(650.0f, 30.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            650.0f + (30.0f * cos(i * twicePi / moonPoints)),
            30.0f  + (18.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();
// Inner
glColor3f(0.55f, 0.55f, 0.55f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(650.0f, 28.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            650.0f + (18.0f * cos(i * twicePi / moonPoints)),
            28.0f  + (11.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// CRATER 4 - large, center right
// Outer
glColor3f(0.68f, 0.68f, 0.68f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(820.0f, 60.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            820.0f + (65.0f * cos(i * twicePi / moonPoints)),
            60.0f  + (40.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();
// Inner
glColor3f(0.55f, 0.55f, 0.55f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(820.0f, 55.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            820.0f + (42.0f * cos(i * twicePi / moonPoints)),
            55.0f  + (25.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// CRATER 5 - small, right edge
// Outer
glColor3f(0.68f, 0.68f, 0.68f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(1050.0f, 40.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            1050.0f + (35.0f * cos(i * twicePi / moonPoints)),
            40.0f   + (22.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();
// Inner
glColor3f(0.55f, 0.55f, 0.55f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(1050.0f, 38.0f);
    for(int i = 0; i <= moonPoints; i++) {
        glVertex2f(
            1050.0f + (22.0f * cos(i * twicePi / moonPoints)),
            38.0f   + (14.0f * sin(i * twicePi / moonPoints))
        );
    }
glEnd();

// SPACESHIP
// Centered around (450, 610)

// SPACESHIP ANIMATION WRAPPER
glPushMatrix();
glTranslatef(shipOffsetX, shipOffsetY, 0.0f);
glScalef(1.0f, 1.0f, 1.0f);



// FLAMES - keep as before
// Flame 1 - center, biggest
glColor3f(1.0f, 0.5f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(435, 555);
    glVertex2f(450, 490);
    glVertex2f(465, 555);
glEnd();

glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(441, 555);
    glVertex2f(450, 505);
    glVertex2f(459, 555);
glEnd();

// Flame 2 - left
glColor3f(1.0f, 0.5f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(410, 555);
    glVertex2f(422, 508);
    glVertex2f(437, 555);
glEnd();

glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(414, 555);
    glVertex2f(423, 518);
    glVertex2f(434, 555);
glEnd();

// Flame 3 - right
glColor3f(1.0f, 0.5f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(463, 555);
    glVertex2f(478, 508);
    glVertex2f(490, 555);
glEnd();

glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(466, 555);
    glVertex2f(477, 518);
    glVertex2f(486, 555);
glEnd();

// Flame 4 - far left
glColor3f(1.0f, 0.4f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(390, 557);
    glVertex2f(402, 520);
    glVertex2f(413, 557);
glEnd();

// Flame 5 - far right
glColor3f(1.0f, 0.4f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(487, 557);
    glVertex2f(498, 520);
    glVertex2f(510, 557);
glEnd();


// ─────────────────────────────────────────
// WHISKERS - orange cat - left (center 410, 618)
// ─────────────────────────────────────────

// TAIL
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_POLYGON);
    glVertex2f(428, 593);
    glVertex2f(435, 588);
    glVertex2f(450, 592);
    glVertex2f(452, 600);
    glVertex2f(445, 605);
    glVertex2f(435, 600);
glEnd();

// BODY - egg oval
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410.0f, 608.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            410.0f + (16.0f * cos(i * 2.0f * PI / 100)),
            608.0f + (20.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// BELLY
glColor3f(1.0f, 0.75f, 0.5f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410.0f, 606.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            410.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            606.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT PAW - peeking out
glColor3f(1.0f, 0.75f, 0.5f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(395.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            395.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// Left paw pads
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(390.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(390.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(395.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(395.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(400.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(400.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT PAW - peeking out
glColor3f(1.0f, 0.75f, 0.5f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(425.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            425.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// Right paw pads
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(420.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(420.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(425.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(425.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(430.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(430.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// LEFT FOOT
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(402.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            402.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// Left foot pads
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(396.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(396.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(402.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(402.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(408.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(408.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT FOOT
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(418.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            418.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// Right foot pads
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(412.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(412.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(418.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(418.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(424.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(424.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// HEAD
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410.0f, 632.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            410.0f + (13.0f * cos(i * 2.0f * PI / 100)),
            632.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT EAR
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_POLYGON);
    glVertex2f(401, 641); glVertex2f(397, 649); glVertex2f(408, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(402, 642); glVertex2f(399, 647); glVertex2f(407, 645);
glEnd();

// RIGHT EAR
glColor3f(0.95f, 0.5f, 0.1f);
glBegin(GL_POLYGON);
    glVertex2f(419, 641); glVertex2f(423, 649); glVertex2f(412, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(418, 642); glVertex2f(421, 647); glVertex2f(413, 645);
glEnd();

// LEFT EYE
if(eyesOpen) {
    glColor3f(0.15f, 0.55f, 0.15f); // green
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(405.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(405.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(405.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(405.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(407.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(407.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    // RIGHT EYE
    glColor3f(0.15f, 0.55f, 0.15f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(415.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(415.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(415.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(415.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(417.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(417.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
} else {
    glColor3f(0.5f, 0.2f, 0.1f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(402, 633); glVertex2f(408, 633);
        glVertex2f(412, 633); glVertex2f(418, 633);
    glEnd();
}

// NOSE
glColor3f(0.9f, 0.4f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(410, 628); glVertex2f(408, 625); glVertex2f(412, 625);
glEnd();

// MOUTH
glColor3f(0.5f, 0.2f, 0.2f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(410, 625); glVertex2f(405, 622);
    glVertex2f(410, 625); glVertex2f(415, 622);
glEnd();

// WHISKER LINES
glColor3f(0.9f, 0.9f, 0.9f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(407, 628); glVertex2f(393, 630);
    glVertex2f(407, 626); glVertex2f(393, 626);
    glVertex2f(413, 628); glVertex2f(427, 630);
    glVertex2f(413, 626); glVertex2f(427, 626);
glEnd();

// ─────────────────────────────────────────
// LUNA - black cat - center (450, 618)
// ─────────────────────────────────────────

// TAIL
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_POLYGON);
    glVertex2f(468, 593); glVertex2f(475, 588);
    glVertex2f(490, 592); glVertex2f(492, 600);
    glVertex2f(485, 605); glVertex2f(475, 600);
glEnd();

// BODY
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(450.0f, 608.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            450.0f + (16.0f * cos(i * 2.0f * PI / 100)),
            608.0f + (20.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// BELLY
glColor3f(0.25f, 0.25f, 0.28f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(450.0f, 606.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            450.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            606.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT PAW
glColor3f(0.2f, 0.2f, 0.22f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(435.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            435.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.35f, 0.25f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(430.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(430.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(435.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(435.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(440.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(440.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT PAW
glColor3f(0.2f, 0.2f, 0.22f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(465.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            465.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.35f, 0.25f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(460.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(460.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(465.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(465.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(470.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(470.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// LEFT FOOT
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(442.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            442.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.35f, 0.25f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(436.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(436.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(442.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(442.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(448.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(448.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT FOOT
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(458.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            458.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.35f, 0.25f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(452.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(452.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(458.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(458.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(464.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(464.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// HEAD
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(450.0f, 632.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            450.0f + (13.0f * cos(i * 2.0f * PI / 100)),
            632.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT EAR
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_POLYGON);
    glVertex2f(441, 641); glVertex2f(437, 649); glVertex2f(448, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(442, 642); glVertex2f(439, 647); glVertex2f(447, 645);
glEnd();

// RIGHT EAR
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_POLYGON);
    glVertex2f(459, 641); glVertex2f(463, 649); glVertex2f(452, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(458, 642); glVertex2f(461, 647); glVertex2f(453, 645);
glEnd();

// MOON SYMBOL
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(450.0f, 642.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(450.0f + (3.5f * cos(i * 2.0f * PI / 100)),
                   642.0f + (3.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glColor3f(0.1f, 0.1f, 0.12f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(451.5f, 642.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(451.5f + (2.5f * cos(i * 2.0f * PI / 100)),
                   642.0f + (2.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// LUNA EYES
if(eyesOpen) {
    glColor3f(0.9f, 0.2f, 0.1f); // red/orange
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(445.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(445.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(445.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(445.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(447.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(447.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.9f, 0.2f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(455.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(455.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(455.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(455.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(457.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(457.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
} else {
    glColor3f(0.5f, 0.1f, 0.1f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(442, 633); glVertex2f(448, 633);
        glVertex2f(452, 633); glVertex2f(458, 633);
    glEnd();
}

// NOSE
glColor3f(0.8f, 0.3f, 0.4f);
glBegin(GL_POLYGON);
    glVertex2f(450, 628); glVertex2f(448, 625); glVertex2f(452, 625);
glEnd();

// MOUTH
glColor3f(0.4f, 0.15f, 0.15f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(450, 625); glVertex2f(445, 622);
    glVertex2f(450, 625); glVertex2f(455, 622);
glEnd();

// WHISKERS
glColor3f(0.6f, 0.6f, 0.6f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(447, 628); glVertex2f(433, 630);
    glVertex2f(447, 626); glVertex2f(433, 626);
    glVertex2f(453, 628); glVertex2f(467, 630);
    glVertex2f(453, 626); glVertex2f(467, 626);
glEnd();

// ─────────────────────────────────────────
// ARTEMIS - white cat - right (490, 618)
// ─────────────────────────────────────────

// TAIL
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_POLYGON);
    glVertex2f(508, 593); glVertex2f(515, 588);
    glVertex2f(530, 592); glVertex2f(532, 600);
    glVertex2f(525, 605); glVertex2f(515, 600);
glEnd();

// BODY
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(490.0f, 608.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            490.0f + (16.0f * cos(i * 2.0f * PI / 100)),
            608.0f + (20.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// BELLY
glColor3f(1.0f, 1.0f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(490.0f, 606.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            490.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            606.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT PAW
glColor3f(1.0f, 1.0f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(475.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            475.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(470.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(470.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(475.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(475.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(480.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(480.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT PAW
glColor3f(1.0f, 1.0f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(505.0f, 600.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            505.0f + (8.0f * cos(i * 2.0f * PI / 100)),
            600.0f + (5.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(500.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(500.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(505.0f, 595.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(505.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   595.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(510.0f, 597.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(510.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   597.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// LEFT FOOT
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(482.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            482.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(476.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(476.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(482.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(482.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(488.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(488.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// RIGHT FOOT
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(498.0f, 589.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            498.0f + (10.0f * cos(i * 2.0f * PI / 100)),
            589.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(0.9f, 0.6f, 0.65f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(492.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(492.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(498.0f, 584.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(498.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   584.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(504.0f, 586.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(504.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                   586.0f + (1.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// HEAD
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(490.0f, 632.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            490.0f + (13.0f * cos(i * 2.0f * PI / 100)),
            632.0f + (13.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// LEFT EAR
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_POLYGON);
    glVertex2f(481, 641); glVertex2f(477, 649); glVertex2f(488, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(482, 642); glVertex2f(479, 647); glVertex2f(487, 645);
glEnd();

// RIGHT EAR
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_POLYGON);
    glVertex2f(499, 641); glVertex2f(503, 649); glVertex2f(492, 646);
glEnd();
glColor3f(1.0f, 0.7f, 0.7f);
glBegin(GL_POLYGON);
    glVertex2f(498, 642); glVertex2f(501, 647); glVertex2f(493, 645);
glEnd();

// MOON SYMBOL
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(490.0f, 642.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(490.0f + (3.5f * cos(i * 2.0f * PI / 100)),
                   642.0f + (3.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();
glColor3f(0.92f, 0.92f, 0.94f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(491.5f, 642.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(491.5f + (2.5f * cos(i * 2.0f * PI / 100)),
                   642.0f + (2.5f * sin(i * 2.0f * PI / 100)));
    }
glEnd();

// ARTEMIS EYES
if(eyesOpen) {
    glColor3f(0.2f, 0.55f, 0.95f); // blue
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(485.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(485.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(485.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(485.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(487.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(487.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.2f, 0.55f, 0.95f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(495.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(495.0f + (4.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (4.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(495.0f, 633.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(495.0f + (2.0f * cos(i * 2.0f * PI / 100)),
                       633.0f + (3.0f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(497.0f, 635.0f);
        for(int i = 0; i <= 100; i++) {
            glVertex2f(497.0f + (1.5f * cos(i * 2.0f * PI / 100)),
                       635.0f + (1.5f * sin(i * 2.0f * PI / 100)));
        }
    glEnd();
} else {
    glColor3f(0.3f, 0.3f, 0.5f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(482, 633); glVertex2f(488, 633);
        glVertex2f(492, 633); glVertex2f(498, 633);
    glEnd();
}

// NOSE
glColor3f(0.9f, 0.4f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(490, 628); glVertex2f(488, 625); glVertex2f(492, 625);
glEnd();

// MOUTH
glColor3f(0.5f, 0.2f, 0.2f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(490, 625); glVertex2f(485, 622);
    glVertex2f(490, 625); glVertex2f(495, 622);
glEnd();

// WHISKERS
glColor3f(0.9f, 0.9f, 0.9f);
glLineWidth(1.0f);
glBegin(GL_LINES);
    glVertex2f(487, 628); glVertex2f(473, 630);
    glVertex2f(487, 626); glVertex2f(473, 626);
    glVertex2f(493, 628); glVertex2f(507, 630);
    glVertex2f(493, 626); glVertex2f(507, 626);
glEnd();



// BOTTOM RIM - narrow flat polygon
glColor3f(0.8f, 0.1f, 0.4f); // dark magenta
glBegin(GL_POLYGON);
    glVertex2f(360, 558);
    glVertex2f(370, 552);
    glVertex2f(530, 552);
    glVertex2f(540, 558);
    glVertex2f(530, 564);
    glVertex2f(370, 564);
glEnd();

// MAIN SAUCER - wide flat polygon, vibrant pink
glColor3f(1.0f, 0.2f, 0.6f); // hot pink/magenta
glBegin(GL_POLYGON);
    glVertex2f(340, 565);
    glVertex2f(360, 555);
    glVertex2f(540, 555);
    glVertex2f(560, 565);
    glVertex2f(550, 585);
    glVertex2f(530, 592);
    glVertex2f(370, 592);
    glVertex2f(350, 585);
glEnd();

// SAUCER TOP STRIP - slightly darker strip
glColor3f(0.85f, 0.15f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(370, 592);
    glVertex2f(380, 598);
    glVertex2f(520, 598);
    glVertex2f(530, 592);
glEnd();

// WINDOWS on saucer - 4 circular windows
// Window 1 - outer ring blue
glColor3f(0.2f, 0.5f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(390.0f, 574.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            390.0f + (14.0f * cos(i * 2.0f * PI / 100)),
            574.0f + (10.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
// Window 1 - inner yellow
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(390.0f, 574.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            390.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            574.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// Window 2
glColor3f(0.2f, 0.5f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(430.0f, 576.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            430.0f + (14.0f * cos(i * 2.0f * PI / 100)),
            576.0f + (10.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(430.0f, 576.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            430.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            576.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// Window 3
glColor3f(0.2f, 0.5f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(470.0f, 576.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            470.0f + (14.0f * cos(i * 2.0f * PI / 100)),
            576.0f + (10.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(470.0f, 576.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            470.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            576.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// Window 4
glColor3f(0.2f, 0.5f, 1.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(510.0f, 574.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            510.0f + (14.0f * cos(i * 2.0f * PI / 100)),
            574.0f + (10.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();
glColor3f(1.0f, 0.85f, 0.0f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(510.0f, 574.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            510.0f + (9.0f * cos(i * 2.0f * PI / 100)),
            574.0f + (6.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();





// DOME MAIN - vibrant cyan blue half circle
glColor4f(0.3f, 0.85f, 1.0f, 0.1f); // vibrant cyan
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(450.0f, 622.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            450.0f + (62.0f * cos(i * 2.0f * PI / 100)),
            622.0f + (55.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// UPPER COLLAR - trapezoidal shape connecting saucer to dome
glColor3f(0.9f, 0.15f, 0.55f); // slightly darker pink
glBegin(GL_POLYGON);
    glVertex2f(380, 598);
    glVertex2f(390, 620);
    glVertex2f(510, 620);
    glVertex2f(520, 598);
glEnd();





// DOME SHINE - white highlight
glColor4f(1.0f, 1.0f, 1.0f, 0.3f);
glBegin(GL_TRIANGLE_FAN);
    glVertex2f(428.0f, 652.0f);
    for(int i = 0; i <= 100; i++) {
        glVertex2f(
            428.0f + (18.0f * cos(i * 2.0f * PI / 100)),
            652.0f + (12.0f * sin(i * 2.0f * PI / 100))
        );
    }
glEnd();

// CAT EARS - on top of dome
// Left ear outer
glColor3f(1.0f, 0.2f, 0.6f); // hot pink
glBegin(GL_POLYGON);
    glVertex2f(410, 665);
    glVertex2f(398, 685);
    glVertex2f(425, 678);
glEnd();
// Left ear inner
glColor3f(1.0f, 0.6f, 0.8f);
glBegin(GL_POLYGON);
    glVertex2f(412, 667);
    glVertex2f(402, 681);
    glVertex2f(423, 676);
glEnd();

// Right ear outer
glColor3f(1.0f, 0.2f, 0.6f);
glBegin(GL_POLYGON);
    glVertex2f(490, 665);
    glVertex2f(502, 685);
    glVertex2f(475, 678);
glEnd();
// Right ear inner
glColor3f(1.0f, 0.6f, 0.8f);
glBegin(GL_POLYGON);
    glVertex2f(488, 667);
    glVertex2f(498, 681);
    glVertex2f(477, 676);
glEnd();





glPopMatrix();


// LANDED TEXT - shows when spaceship lands and mouse is clicked
if(showLandedText) {
    glColor3f(1.0f, 1.0f, 0.5f);
    glRasterPos2f(450.0f, 200.0f);
    char msg[] = "We have landed!";
    for(int i = 0; msg[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, msg[i]);
    }
}


  glutSwapBuffers();
}
void sound() {
    PlaySound("Star Wars Anakin And Padme Theme.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(150, 0);
    glutCreateWindow("Whisker's Journey");
    //glutFullScreen(); //for presentation
    init();
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutTimerFunc(16, moveShip, 0);
    glutTimerFunc(80, twinkleStars, 0);
    glutTimerFunc(3000, blinkEyes, 0);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    //sound();
    glutMainLoop();
    return 0;
}
