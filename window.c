#include <GL4D/gl4dp.h>
#include <GL4D/gl4duw_SDL2.h>

static void draw(void){
    gl4dpClearScreenWith(RGB(120,70,30));
    gl4dpUpdateScreen(NULL);
}

static void quit(void){
    gl4duClean(GL4DU_ALL);
}

int main(int argc, char ** argv){
    if(!gl4duwCreateWindow(argc,argv,"Fakir",10,10, 760, 960, GL4DW_SHOWN))return 1;
    gl4dpInitScreen();
    atexit(quit);
    gl4duwDisplayFunc(draw);
    gl4duwMainLoop();
    return 0;
}
