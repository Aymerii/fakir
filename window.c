#include <GL4D/gl4dp.h>
#include <GL4D/gl4duw_SDL2.h>

static void draw(void){
    gl4dpClearScreenWith(RGB(15,15,25));

    gl4dpSetColor(RGB(50, 28, 12));
    for(int y =30 ; y < 930;y++){
        for(int x=110 ; x < 610 ; x++){
            gl4dpPutPixel(x,y);
        }
    }

    for(int y=40; y < 920; y++){
        int r = 80 + (y -40) * 50/ 880;
        int g = 45 + (y -40) * 35 /880;
        int b = 20 + (y -40) * 20/ 880;
        gl4dpSetColor(RGB(r, g, b));
        for(int x= 120; x < 600; x++){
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
    gl4duwMainLoop();
    return 0;
}
