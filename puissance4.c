// ldd: -lncurses
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

void INIT_SCREEN (void) {
  initscr();
  raw();
  keypad(stdscr, TRUE);
  noecho();
}

void DONE_SCREEN (void) {
  endwin();
  exit(0);
}


#define PLAYERS 2
char CHIP[PLAYERS] = "XO";

#define SIZE 16

char board[SIZE][SIZE];

void init_board(void){
  for (int i=0 ;i<SIZE; i++){ // i = lignes
    for (int j=0 ;j<SIZE; j++){ //j = colonnes
      board[i][j]=' ';
    }
  }
}

void draw_board(void){
  move(0,0);//place le curseur en haut à gauche on fait ca pour que l'affichage de la grille se fais au meme endroit à chaque fois
  for (int i=SIZE-1; i>=0; i--) {//de bas en haut
    for (int j=0; j<SIZE;j++){
    printw("|%c", board[i][j]);
  }
    printw("|\n");
  }
  
  printw("+");
  for (int k=0; k<SIZE;k++){
    printw("-+");
  }
  printw("\n");

  for (int j=0;j<SIZE;j++) {
  printw(" %c", 'A'+j); //A+1= B
  }
  printw("\n");
  refresh();
}


int get_col(void) {
  int tch;
  while (1) {
      tch = getch();//lit les touches
      if (tch == KEY_BACKSPACE) {
          return -1;
      }else if (tch>='A' && tch<='A'+SIZE) {
            return tch-'A';
          }
      }
 }


int add_coin(int col, int player) {
    for (int i=0; i<SIZE; i++) {
        if (board[i][col]== ' ') {  
            board[i][col] = CHIP[player];//Place un pion X=0 et O=1
            //changement de joueur
            if (player == 0) {
              return 1;  // Joueur O
          }else{
              return 0;  // Joueur X
          }
        }
    }
    return player;
}


int game_over(void){
  int rempli=1;//On suppose que la grille est rempli
  for(int i=0; i>=0;i++){
    for(int j=0; j>=0; j++){
      if (board[i][j] ==' '){
      rempli=0;
  		return rempli;
   }else{
   char player=board[i][j]; //On regarde quel joueur occupe cette case
  
  //Horizontal
  if (j<=SIZE-4 && //il reste assez de colonnes / assez de place pour regarder
     board[i][j]==player && //la case actuel
     board[i][j+1]==player && //case à droite
     board[i][j+2]==player && //2 case à droite
     board[i][j+3]==player) { //3 case à droite
     return player; //Joueur qui a gagné
     }
  //Vertical
  if (i<=SIZE-4 &&
  board[i][j]==player &&    
  board[i+1][j] == player &&
  board[i+2][j] == player &&
  board[i+3][j] == player) {
  return player;
                }
  // Diagonale bas droite
  if (i <= SIZE - 4 && j <= SIZE - 4 &&
    board[i][j]==player &&    
	  board[i+1][j+1] == player &&
    board[i+2][j+2] == player &&
    board[i+3][j+3] == player) {
    return player;
    }
  // Diagonale bas gauche
  if (i <= SIZE - 4 && j >= 3 &&
    board[i][j]==player &&    
    board[i+1][j-1] == player &&
    board[i+2][j-2] == player &&
    board[i+3][j-3] == player) {
    return player;
                }
      }
    }
  }
  return rempli;
}


void play(void){
	int player = 0; //Joueur X commence
    init_board(); 
    draw_board(); 

    while (1) {
    int col = get_col(); //
    if (col == -1) { 
    DONE_SCREEN(); //quitte
    }
    player = add_coin(col, player);
    draw_board();//màj de la grille
      
      int result = game_over();
      if (result == 1) {
        printw("Egalité \n");
        refresh();
        break;//Sors de la boucle
      } else if (result != 0) {
        printw("Le joueur %c a gagné \n", result);
        refresh();
        break;
      }
    }
}
        
 
int main (void) {
  INIT_SCREEN();
  init_board();
  play();
  getch();
  DONE_SCREEN();
}