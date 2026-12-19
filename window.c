#include <GL4D/gl4dp.h>
#include <GL4D/gl4duw_SDL2.h>

static int lanceur_x = 360;

static void touche(int k){
    if(k == GL4DK_LEFT && lanceur_x > 150)lanceur_x -= 10;
    if(k == GL4DK_RIGHT && lanceur_x < 570)lanceur_x += 10;
}

static void carre_plein(int cx, int cy, int r){
    for(int y = cy-r; y <= cy+r; y++){
        for(int x = cx-r; x <= cx+r; x++){
            gl4dpPutPixel(x, y);
        }
    }
}

static void draw(void){
    gl4dpClearScreenWith(RGB(15,15,25));
    //dessin du cadre fakir
    gl4dpSetColor(RGB(50, 28, 12));
    for(int y =30 ; y < 930;y++){
        for(int x=110 ; x < 610 ; x++){
            gl4dpPutPixel(x,y);
        }
    }
    //dessin du dégradé
    for(int y=40; y < 920; y++){
        int r = 80 + (y -40) * 50/ 880;
        int g = 45 + (y -40) * 35 /880;
        int b = 20 + (y -40) * 20/ 880;
        gl4dpSetColor(RGB(r, g, b));
        for(int x= 120; x < 600; x++){
            gl4dpPutPixel(x,y);
        }
    }
    //dessin des clous
    gl4dpSetColor(RGB(200, 200, 200));
    int ligne = 0;
    for(int y = 200; y < 800; y+= 50){
        for(int x = 140; x < 580; x+= 50){
            if(ligne % 2 == 1){
                carre_plein(x+25,y, 4);
            }
            else{
                carre_plein(x,y, 4);
            }
        }
        ligne++;
    }
    //dessin des zones score
    gl4dpSetColor(RGB(50, 28, 12));
    for(int i = 1; i <= 4; i++){
        int x = 120 + i * 96;
        for(int y = 40; y < 140; y++){
            gl4dpPutPixel(x,y);
        }
    }
    //dessin du lanceur
    gl4dpSetColor(RGB(200, 160, 50));
    for(int y = 850; y < 865; y++){
        for(int x = lanceur_x-30; x < lanceur_x+30 ; x++){
            gl4dpPutPixel(x,y);
        }
    }
    
    gl4dpUpdateScreen(NULL);
}

static void quit(void){
    gl4duClean(GL4DU_ALL);
}

int main(int argc, char ** argv){
    if(!gl4duwCreateWindow(argc,argv,"Fakir",10,10, 720, 960, GL4DW_SHOWN))return 1;
    gl4dpInitScreen();
    atexit(quit);
    gl4duwDisplayFunc(draw);
    gl4duwKeyDownFunc(touche);
    gl4duwMainLoop();
    return 0;
}
