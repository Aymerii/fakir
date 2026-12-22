#include <GL4D/gl4dp.h>
#include <GL4D/gl4duw_SDL2.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//var 
static int lanceur_x = 360;
static int bille_lancee = 0;
static float bille_x, bille_y;
static float bille_vitesse = 0;
static float bille_vitesse_x = 0;
//var jeu
static int score = 0;
static int points[5] = {10, 50, 100, 50, 10};
static int billes_restantes = 5;
static int case_gagnee = -1;
static int touches[108];

//configuration des touches
static void touche(int k){
    //relancer une partie
    if(k == GL4DK_r && billes_restantes == 0 && bille_lancee == 0){
        billes_restantes = 5;
        score = 0;
        case_gagnee = -1;
        for(int i = 0; i < 108; i++)touches[i] = 0;
    }
    if(billes_restantes == 0)return;
    if(k == GL4DK_LEFT && lanceur_x > 160)lanceur_x -= 10;
    if(k == GL4DK_RIGHT && lanceur_x < 560)lanceur_x += 10;
    if(k == GL4DK_SPACE && bille_lancee == 0){
        bille_lancee = 1;
        bille_x = lanceur_x + rand()%5 - 2;
        bille_y = 840;
        bille_vitesse = 0;
        bille_vitesse_x = 0;
        billes_restantes -= 1;
        case_gagnee = -1;
        for(int i = 0; i < 108; i++)touches[i] = 0;
    }
}

//process
static void simulation(void){
    if(bille_lancee == 1){
        //gravité avec acceleration vitesse
        bille_vitesse += 0.1;
        bille_y -= bille_vitesse;
        bille_x += bille_vitesse_x;
        //rebond contre les mur
        if(bille_x < 127 && bille_vitesse_x < 0)bille_vitesse_x = -bille_vitesse_x;
        if(bille_x > 593 && bille_vitesse_x > 0)bille_vitesse_x = -bille_vitesse_x;
        //rebond contre les separations des cases scores
        if(bille_y < 140){
            for(int i = 1; i <= 4; i++){
                int x = 120 + i * 96;
                if(bille_x > x-7 && bille_x < x && bille_vitesse_x > 0)bille_vitesse_x = -bille_vitesse_x;
                if(bille_x < x+7 && bille_x >= x && bille_vitesse_x < 0)bille_vitesse_x = -bille_vitesse_x;
            }
        }
        //verification si collision avec clous
        int ligne = 0;
        int numero = 0;
        int cx;
        for(int y = 200; y < 800; y+= 50){
            for(int x = 148; x < 580; x+= 50){
                if(ligne % 2 == 1){
                    cx = x + 25;
                }
                else{
                    cx = x;
                }
                //rebond contre les clous
                if(pow((bille_x - cx),2) + pow((bille_y -y),2) < pow(13,2)){
                    touches[numero] = 1;
                    if(bille_y > y && bille_vitesse > 0)bille_vitesse = -bille_vitesse * 0.6; //pour que la bille perde de la vitesse
                    if(bille_y < y && bille_vitesse < 0)bille_vitesse = -bille_vitesse * 0.6;
                    bille_vitesse_x = (bille_x - cx) /4;
                    if(bille_vitesse_x == 0)bille_vitesse_x = 1;//cas ou la bille est pile poil au dessus du clous
                }
                numero++;
            }
            ligne++;
        }
    }
    if(bille_y < 45 && bille_lancee == 1){
        bille_lancee = 0;
        int case_n = (bille_x -120) /96;
        score += points[case_n];
        case_gagnee = case_n;
        if(billes_restantes == 0)printf("Score final est de %d pts !\nAppuie sur R pour rejouer\n",score);
    }
}

static void cercle_plein(int cx, int cy, int r){
    for(int y = cy-r; y <= cy+r; y++){
        for(int x = cx-r; x <= cx+r; x++){
            if((x-cx)*(x-cx) + (y-cy)*(y-cy) <= r*r)gl4dpPutPixel(x, y);
        }
    }
}

static void rectangle_plein(int rx, int ry, int largeur, int hauteur){
    for(int y = ry; y < ry + hauteur; y++){
        for(int x = rx; x < rx + largeur ; x++){
            gl4dpPutPixel(x,y);
        }
    }
}

//fonction affichage chiffre score
static void chiffre(int n, int x, int y){
    if(n != 1 && n != 4)rectangle_plein(x,y+36 ,20,4); //barre haut 
    if(n != 0 && n != 1 && n != 7)rectangle_plein(x,y+18, 20,4); // barre milieu
    if(n != 1 && n != 4 && n != 7)rectangle_plein(x,y, 20,4); //barre bas
    if(n != 1 && n != 2 && n != 3 && n != 7)rectangle_plein(x, y+20 ,4,20); //barre haut gauche
    if(n != 5 && n != 6)rectangle_plein(x+16, y+20 ,4,20); // barre haut droite
    if(n == 0 || n == 2 || n == 6 || n == 8)rectangle_plein(x,y, 4, 20); //barre bas gauche
    if(n != 2)rectangle_plein(x+16,y, 4,20); //barre bas droite
}

static void projecteur(int lampe_x, int bas_gauche, int bas_droite, int r, int g, int b){
    GLuint * pixels = gl4dpGetPixels();
    for(int y = 40 ; y < 800 ; y++){
        int gauche = bas_gauche +(y -40) *(lampe_x - bas_gauche)/ 760;
        int droite = bas_droite +(y -40) *(lampe_x -bas_droite)/ 760;
        for(int x = gauche ; x < droite; x++){
            int fond = pixels[y * 720 + x];
            int rouge = RED(fond) + r;
            int vert = GREEN(fond)+ g;
            int bleu = BLUE(fond) + b;
            if(rouge > 255)rouge = 255;
            if(vert > 255)vert = 255;
            if(bleu > 255)bleu = 255;
            gl4dpSetColor(RGB(rouge, vert, bleu));
            gl4dpPutPixel(x,y);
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
    
    //case gagnée allumée
    if(case_gagnee != -1){
        gl4dpSetColor(RGB(40, 120, 60));
        rectangle_plein(120 + case_gagnee * 96, 40, 96, 100);
    }
    
    //dessin des projecteurs
    projecteur(60, 150, 450, 50, 0, 0);
    projecteur(660, 270, 570, 0, 0, 50);

    //dessin des lampes
    gl4dpSetColor(RGB(100, 100, 110));
    cercle_plein(60, 800, 18);
    cercle_plein(660, 800, 18);
    gl4dpSetColor(RGB(255, 170, 120));
    cercle_plein(60, 800, 10);
    gl4dpSetColor(RGB(120, 170, 255));
    cercle_plein(660, 800, 10);
    
    //dessin des clous
    int ligne = 0;
    int numero = 0;
    for(int y = 200; y < 800; y+= 50){
        for(int x = 148; x < 580; x+= 50){
            if(touches[numero] == 1)gl4dpSetColor(RGB(255, 220, 80));
            else gl4dpSetColor(RGB(200, 200, 200));
            numero++;
            if(ligne % 2 == 1){
                cercle_plein(x+25,y, 6);
            }
            else{
                cercle_plein(x,y, 6);
            }
        }
        ligne++;
    }
    
    //dessin des zones score
    gl4dpSetColor(RGB(200, 160, 50));
    for(int i = 1; i <= 4; i++){
        int x = 120 + i * 96;
        for(int y = 40; y < 140; y++){
            gl4dpPutPixel(x,y); 
        }
    }
    //dessin des points de chaque case score
    for(int i = 0; i < 5; i++){
        int x = 120 + i * 96;
        if(points[i] == 100){
            chiffre(points[i] /100, x+3, 60);
            chiffre(points[i] /10 %10, x+33, 60);
            chiffre(points[i] %10, x+63, 60);
        }
        else{
            chiffre(points[i] /10, x+23, 60);
            chiffre(points[i] %10, x+53, 60);
        }
    }

    //dessin du lanceur
    for(int y = 850; y < 865; y++){
        for(int x = lanceur_x-40; x < lanceur_x+40 ; x++){
            int pos = x - (lanceur_x -40);
            int r = 220 - pos * 180 / 80;
            int b = 40 + pos * 180 / 80;
            gl4dpSetColor(RGB(r, 40, b));
            gl4dpPutPixel(x,y);
        }
    }
    
    //dessin de la bille
    gl4dpSetColor(RGB(255, 220, 80));
    if(bille_lancee == 0 && billes_restantes > 0)cercle_plein(lanceur_x, 840, 7);
    if(bille_lancee == 1)cercle_plein(bille_x, bille_y, 7);

    //dessin des billes restantes
    for(int i = 0; i < billes_restantes; i++){
        int x = 15 + i * 20;
        cercle_plein(x, 900, 7);
    }
    //dessin du score
    gl4dpSetColor(RGB(200, 160, 50));
    chiffre(score/100, 620, 880);
    chiffre(score/ 10 %10, 650, 880);
    chiffre(score %10, 680, 880);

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
    gl4duwIdleFunc(simulation);
    srand(time(NULL));
    gl4duwMainLoop();
    return 0;
}
