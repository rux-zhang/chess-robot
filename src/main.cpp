#pragma region VEXcode Generated Robot Configuration

#include "vex.h"

using namespace vex;

// Brain should be defined by default
brain Brain;


// START IQ MACROS
#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
// END IQ MACROS


// Robot configuration code.
inertial BrainInertial = inertial();
motor GantryX = motor(PORT6, false);
motor GantryY = motor(PORT9, false);
motor GantryZ = motor(PORT11, true);
motor Claw = motor(PORT1, false);
touchled TouchS = touchled(PORT2);
controller Controller = controller();
bumper Bumper10 = bumper(PORT10);


// generating and setting random seed
void initializeRandomSeed(){
  wait(100,msec);
  double xAxis = BrainInertial.acceleration(xaxis) * 1000;
  double yAxis = BrainInertial.acceleration(yaxis) * 1000;
  double zAxis = BrainInertial.acceleration(zaxis) * 1000;
  // Combine these values into a single integer
  int seed = int(
    xAxis + yAxis + zAxis
  );
  // Set the seed
  srand(seed); 
}



void vexcodeInit() {

  // Initializing random seed.
  initializeRandomSeed(); 
}


// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;
// define variables used for controlling motors based on controller inputs
bool ControllerLeftShoulderControlMotorsStopped = true;
bool ControllerRightShoulderControlMotorsStopped = true;
bool eButtonsControlMotorsStopped = true;
bool fButtonsControlMotorsStopped = true;

// define a task that will handle monitoring inputs from Controller
int rc_auto_loop_function_Controller() {
  // process the controller input every 20 milliseconds
  // update the motors based on the input values
  while(true) {
    if(RemoteControlCodeEnabled) {
      // check the ButtonLUp/ButtonLDown status to control GantryZ
      if (Controller.ButtonLUp.pressing()) {
        GantryZ.spin(forward);
        ControllerLeftShoulderControlMotorsStopped = false;
      } else if (Controller.ButtonLDown.pressing()) {
        GantryZ.spin(reverse);
        ControllerLeftShoulderControlMotorsStopped = false;
      } else if (!ControllerLeftShoulderControlMotorsStopped) {
        GantryZ.stop();
        // set the toggle so that we don't constantly tell the motor to stop when the buttons are released
        ControllerLeftShoulderControlMotorsStopped = true;
      }
      // check the ButtonRUp/ButtonRDown status to control Claw
      if (Controller.ButtonRUp.pressing()) {
        Claw.spin(forward);
        ControllerRightShoulderControlMotorsStopped = false;
      } else if (Controller.ButtonRDown.pressing()) {
        Claw.spin(reverse);
        ControllerRightShoulderControlMotorsStopped = false;
      } else if (!ControllerRightShoulderControlMotorsStopped) {
        Claw.stop();
        // set the toggle so that we don't constantly tell the motor to stop when the buttons are released
        ControllerRightShoulderControlMotorsStopped = true;
      }
      // check the ButtonEUp/ButtonEDown status to control GantryX
      if (Controller.ButtonEUp.pressing()) {
        GantryX.spin(forward);
        eButtonsControlMotorsStopped = false;
      } else if (Controller.ButtonEDown.pressing()) {
        GantryX.spin(reverse);
        eButtonsControlMotorsStopped = false;
      } else if (!eButtonsControlMotorsStopped) {
        GantryX.stop();
        // set the toggle so that we don't constantly tell the motor to stop when the buttons are released
        eButtonsControlMotorsStopped = true;
      }
      // check the ButtonFUp/ButtonFDown status to control GantryY
      if (Controller.ButtonFUp.pressing()) {
        GantryY.spin(forward);
        fButtonsControlMotorsStopped = false;
      } else if (Controller.ButtonFDown.pressing()) {
        GantryY.spin(reverse);
        fButtonsControlMotorsStopped = false;
      } else if (!fButtonsControlMotorsStopped) {
        GantryY.stop();
        // set the toggle so that we don't constantly tell the motor to stop when the buttons are released
        fButtonsControlMotorsStopped = true;
      }
    }
    // wait before repeating the process
    wait(20, msec);
  }
  return 0;
}

task rc_auto_loop_task_Controller(rc_auto_loop_function_Controller);

#pragma endregion VEXcode Generated Robot Configuration


//----------------------------------------------------------------------------
//
//    Module:       main.cpp
//    Author:       Andrey Kovalskiy, Emilien Lavallee, John Gao and Rux Zhang
//    Created:      2026-11-06
//    Description:  Chess Robot
//
//----------------------------------------------------------------------------

#include "iq_cpp.h"

using namespace vex;

// CONSTS

const float zTurnsPerSquare = 1.35;
const float xTurnsPerSquare = 0.4;
const float xGantrySpeed = 20;
const float zGantrySpeed = 20;
const float yGantrySpeed = 20;
const float clawSpeed = 20;
const float travelHeight = 0;
const float cSpeed[13] ={0,2.5,2.8,2.8,2.8,3.1,3.2,2.5,2.8,2.8,2.8,3.1,3.2};
const float grabDepth[13] = {0,2,1.85,1.7, 1.7, 1.4, 1.3, 2, 1.8, 1.7, 1.6, 1.4, 1.3};


const float pawnHeight = 35.33; // in mm
const float knightHeight = 45.15;
const float bishopHeight = 56.7;
const float rookHeight = 40.81;
const float queenHeight = 70.03;
const float kingHeight = 78.95;

const float normal_height = 140.0;


// ENUMS

// Player type
const int PLAYER = 1;
const int ENGINE = 2;

// Piece type
const int EMPTY = 0;
const int WPAWN = 1;
const int WROOK = 2;
const int WKNIGHT = 3;
const int WBISHOP = 4;
const int WQUEEN = 5;
const int WKING = 6;
const int BPAWN = 7;
const int BROOK = 8;
const int BKNIGHT = 9;
const int BBISHOP = 10;
const int BQUEEN = 11;
const int BKING = 12;

//STRUCTS

struct Move {
  int piece;
  int initial_x;
  int initial_y;
  int final_x;
  int final_y;
};

struct GameState {
  int board[8][8] = {
    {WROOK, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BROOK},
    {WKNIGHT, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BKNIGHT},
    {WBISHOP, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BBISHOP},
    {WQUEEN, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BQUEEN},
    {WKING, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BKING},
    {WBISHOP, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BBISHOP},
    {WKNIGHT, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BKNIGHT},
    {WROOK, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, BPAWN, BROOK},
    // flipped state. we don't use this currently
    // {WROOK, WKNIGHT, WBISHOP, WKING, WQUEEN, WBISHOP, WKNIGHT, WROOK},
    // {WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN},
    // {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    // {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    // {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    // {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    // {BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN},
    // {BROOK, BKNIGHT, BBISHOP, BKING, BQUEEN, BBISHOP, BKNIGHT, BROOK},
  }; // Current board state
  int current_player; // Player whose turn it currently is
  int white_player; // Player who plays white
};

// CHESS ENGINE CODE

/*
* =============================================================================================
* DISCLAIMER
* =============================================================================================
*
* We (Andrey, Rux, Emilien and John) have not written this part of the code. The code is based
* on Harm Geert Muller's chess engine called Micro-Max. We have used artificial intelligence,
* namely the Claude models from Anthropic, to modify the original source code. This is because
* the original source is obfuscated and we needed an interface to access the chess engine from
* our VEX code.
*
* Micro-Max can be found at
* https://home.hccnet.nl/h.g.muller/max-src2.html
*/

namespace mm {

typedef signed char sc;

#define W(A) while(A)
#define K(A,B) rd(A+(B&8)+S*(B&7))
#define J(A) K(y+A,b[y])-K(x+A,u)-K(H+A,t)

#define U ((1<<8)+8)
struct _ {int K,V;sc X,Y,D;} A[U+8];

int V=112,M=136,S=128,I=8e4,C=799,Q,N,i;

int O=128;
sc K,L,
w[]={0,1,1,3,-1,3,5,9},
o[]={-16,-15,-17,0,1,16,0,1,16,15,17,0,14,18,31,33,0,
     7,-1,11,6,8,3,6,
     6,3,5,7,4,5,3,6},
b[129],
T[1035];

static inline int rd(int off){ int v; memcpy(&v,T+off,4); return v; }

int D(int k,int q,int l,int e,int J,int Z,int E,int z,int n)
{
 int j,r,m,v,d,h,i=9,F,G;
 sc t,p,u,x,y,X,Y,H,B;
 struct _*a=A;

 j=(k*E^J)&U-9;
 W((h=A[++j].K)&&h-Z&&--i);
 a+=i?j:0;
 if(a->K)
 {d=a->D;v=a->V;X=a->X;
  if(d>=n)
  {if(v>=l|X&S&&v<=q|X&8)return v;
   d=n-1;
  }X&=~M;Y=a->Y;
  Y=d?Y:0;
 }else d=X=Y=0;
 N++;
 W(d++<n|z==8&N<50&d<98)
 {x=B=X;
  Y|=8&Y>>4;
  m=d>1?-I:e;
  do{u=b[x];
   if(u&k)
   {r=p=u&7;
    j=o[p+16];
    W(r=p>2&r<0?-r:-o[++j])
    {A:
     y=x;F=G=S;
     do{H=y+=r;
      if(Y&8)H=y=Y&~M;
      if(y&M)break;
      if(p<3&y==E)H=y^16;
      t=b[H];if(t&k|p<3&!(r&7)!=!t)break;
      i=99*w[t&7];
      if(i<0||E-S&&b[E]&&y-E<2&E-y<2)m=I;
      if(m>=l)goto C;

      if(h=d-(y!=z))
      {v=p<6?b[x+8]-b[y+8]:0;
       b[G]=b[H]=b[x]=0;b[y]=u&31;
       if(!(G&M)){b[F]=k+6;v+=30;}
       if(p<3)
       {v-=9*(((x-2)&M||b[x-2]!=u)+
              ((x+2)&M||b[x+2]!=u)-1);
        if(y+r+1&S){b[y]|=7;i+=C;}
       }
       v=-D(24-k,-l-(l>e),m>q?-m:-q,-e-v-i,
            J+J(0),Z+J(8)+G-S,F,y,h);
       v-=v>e;
       if(z==9)
       {if(v!=-I&x==K&y==L)
        {Q=-e-i;O=F;return l;}
        v=m;
       }
       b[G]=k+38;b[F]=b[y]=0;b[x]=u;b[H]=t;
       if(Y&8){m=v;Y&=~8;goto A;}
       if(v>m){m=v;X=x;Y=y|S&G;}
      }
      t+=p<5;
      if(p<3&6*k+(y&V)==S
          ||(u&~24)==36&j==7&&
          G&M&&b[G=(x|7)-(r>>1&7)]&32
          &&!(b[G^1]|b[G^2])
      ){F=y;t--;}
     }W(!t);
  }}}W((x=x+9&~M)-B);
C:if(m>I/4|m<-I/4)d=99;
  m=m+I?m:-D(24-k,-I,I,0,J,Z,S,S,1)/2;
  if(!a->K|(a->X&M)!=M|a->D<=d)
  {a->K=Z;a->V=m;a->D=d;A->K=0;
   a->X=X|8*(m>q)|S*(m<l);a->Y=Y;
  }
 }
 if(z&8){K=X;L=Y&~M;}
 return m;
}

static int side=8;

void init()
{
 int j;
 for(i=0;i<8;i++)
 {b[i]=(b[i+V]=o[i+24]+40)+8;b[i+16]=18;b[i+96]=9;
  for(j=0;j<8;j++)b[16*j+i+8]=(i-4)*(i-4)+(j-3.5)*(j-3.5);
 }
 for(i=M;i<1035;i++)T[i]=rand()>>9;
 side=8;
 O=S;
}

bool play(const char*in,char*out)
{
 N=0;
 K=in[0]-16*in[1]+C;L=in[2]-16*in[3]+C;
 for(int a=0;a<U+8;a++)A[a].K=0;
 if(D(side,-I,I,Q,1,1,O,9,2)!=I)return false;
 side^=24;

 N=0;
 for(int a=0;a<U+8;a++)A[a].K=0;
 D(side,-I,I,Q,1,1,O,8,0);
 out[0]='a'+(K&7);out[1]='8'-(K>>4);
 out[2]='a'+(L&7);out[3]='8'-(L>>4);out[4]=0;

 for(int a=0;a<U+8;a++)A[a].K=0;
 D(side,-I,I,Q,1,1,O,9,2);
 side^=24;
 return true;
}
}

#undef W
#undef K
#undef J
#undef U

void chess_init(){ mm::init(); }
bool chess_move(const char*in,char*out){ return mm::play(in,out); }
/*
* =============================================================================================
* END OF UNCLAIMED CODE
* =============================================================================================
*
* This is the end of the code that we do not claim. The code that follows is our own code
*/

int min(int x, int y) {
  if (x < y) {
    return x;
  } else {
    return y;
  }
}

void convertEngine(int initial_x,int initial_y, int final_x, int final_y,char movePlayed[5])
{
  movePlayed[0]= 'a' + (initial_x);
  movePlayed[1]= initial_y +'1';
  movePlayed[2]= 'a' + (final_x);
  movePlayed[3]= final_y +'1';
  movePlayed[4] = 0;
}

void convertBack(int &initial_x, int &initial_y, int &final_x, int &final_y,char movePlayed[5]){
  initial_x = movePlayed[0] -  'a';
  initial_y = movePlayed[1] -'1';
  final_x   = movePlayed[2] - 'a';
  final_y   = movePlayed[3] -'1';
}

bool compute_next_move(char movePlayed[5], char robotMove[5], Move &move, GameState &game_state) {
  convertEngine(move.initial_x,move.initial_y,move.final_x,move.final_y,movePlayed);
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print(movePlayed);
  wait(5, seconds);
  bool validation = chess_move(movePlayed, robotMove);
  if (validation) {
    convertBack(move.initial_x,move.initial_y,move.final_x,move.final_y,
robotMove);
    move.piece = game_state.board[move.initial_x][move.initial_y];
    Brain.Screen.print("%s",robotMove);
    Brain.Screen.newLine();
    Brain.Screen.print("Move: %d, %d", move.initial_x, move.initial_y);
    Brain.Screen.newLine();
    Brain.Screen.print("%d, %d", move.final_x, move.final_y);
    game_state.board[move.initial_x][move.initial_y] = EMPTY;
    game_state.board[move.final_x][move.final_y] = move.piece;
  } else {
    Brain.Screen.print("Illegal move");
  }
  return validation;
}


// FUNCTIONS FOR MOVEMENT

bool isWPiece(int piece) {
  return piece == WPAWN || piece == WROOK || piece == WKNIGHT ||
         piece == WBISHOP || piece == WQUEEN || piece == WKING;
}

bool isBPiece(int piece) {
  return piece == BPAWN || piece == BROOK || piece == BKNIGHT ||
         piece == BBISHOP || piece == BQUEEN || piece == BKING;
}

void resetMask(bool mask[8][8]) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      mask[i][j] = false;
    }
  }
}


bool knightMoveMask(bool mask [8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  bool can_move = false;
  int knightMoves[8][2] = {{x - 1, y + 2}, {x + 1, y + 2}, {x + 2, y + 1},
                           {x + 2, y - 1}, {x + 1, y - 2}, {x - 1, y - 2},
                           {x - 2, y - 1}, {x - 2, y + 1}};
  for (int i = 0; i < 8; i++) {
    int moveX = knightMoves[i][0];
    int moveY = knightMoves[i][1];
    if(moveX >= 0 && moveY >= 0 && moveX < 8 && moveY < 8) {
	    if (game_state.board[moveX][moveY] == EMPTY) {
        can_move = true;
		    mask[moveX][moveY] = 1;
      }
      else {
        if (isWhite) {
          if (isBPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != BKING) {
            can_move = true;
            mask[moveX][moveY] = 1;
          }
        }
        else {
          if (isWPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != WKING) {
            can_move = true;
            mask[moveX][moveY] = 1;
          }
        }
      }
    }
  }
  return can_move;
}

bool pawnMoveMask(bool mask[8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  if (isWhite) {
    if (y + 1 < 8 && game_state.board[x][y + 1] == EMPTY) {
      mask[x][y + 1] = 1;

      if (y == 1 && game_state.board[x][y + 2] == EMPTY) {
        mask[x][y + 2] = 1;
      }
    }

    int captures[2][2] = {{x + 1, y + 1}, {x - 1, y + 1}};
    for (int i = 0; i < 2; i++) {
      int moveX = captures[i][0];
      int moveY = captures[i][1];

      if (moveX >= 0 && moveY >= 0 && moveX < 8 && moveY < 8) {
        if (isBPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != BKING) {
          mask[moveX][moveY] = 1;
        }
      }
    }
  }
  else {
    if (y - 1 >= 0 && game_state.board[x][y - 1] == EMPTY) {
      mask[x][y - 1] = 1;

      if (y == 6 && game_state.board[x][y - 2] == EMPTY) {
        mask[x][y - 2] = 1;
      }
    }

    int captures[2][2] = {{x + 1, y - 1}, {x - 1, y - 1}};
    for (int i = 0; i < 2; i++) {
      int moveX = captures[i][0];
      int moveY = captures[i][1];

      if (moveX >= 0 && moveY >= 0 && moveX < 8 && moveY < 8) {
        if (isWPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != WKING) {
          mask[moveX][moveY] = 1;
        }
      }
    }
  }
  for(int i = 0; i < 8; i ++) {
    for (int j = 0; j < 8; j ++) {
      if (mask[i][j] == 1) {
        return true;
      }
    }
  }
  return false;
}


bool rookMoveMask(bool mask[8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  bool can_move = false;
  if (isWhite) {

    bool blocked = false;
    for (int up = y + 1; up < 8 && !blocked; up++) {
      if (game_state.board[x][up] == EMPTY) {
        mask[x][up] = 1;
        can_move = true;
      } else {
        if (isBPiece(game_state.board[x][up]) && game_state.board[x][up] != BKING) {
          mask[x][up] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int down = y - 1; down >= 0 && !blocked; down--) {
      if (game_state.board[x][down] == EMPTY) {
        mask[x][down] = 1;
        can_move = true;
      } else {
        if (isBPiece(game_state.board[x][down]) && game_state.board[x][down] != BKING) {
          mask[x][down] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int right_dir = x + 1; right_dir < 8 && !blocked; right_dir++) {
      if (game_state.board[right_dir][y] == EMPTY) {
        mask[right_dir][y] = 1;
        can_move = true;
      } else {
        if (isBPiece(game_state.board[right_dir][y]) && game_state.board[right_dir][y] != BKING) {
          mask[right_dir][y] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int left_dir = x - 1; left_dir >= 0 && !blocked; left_dir--) {
      if (game_state.board[left_dir][y] == EMPTY) {
        mask[left_dir][y] = 1;
        can_move = true;
      } else {
        if (isBPiece(game_state.board[left_dir][y]) && game_state.board[left_dir][y] != BKING) {
          mask[left_dir][y] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }
  }
  else {
    bool blocked = false;
    for (int up = y + 1; up < 8 && !blocked; up++) {
      if (game_state.board[x][up] == EMPTY) {
        mask[x][up] = 1;
        can_move = true;
      } else {
        if (isWPiece(game_state.board[x][up]) && game_state.board[x][up] != WKING) {
          mask[x][up] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int down = y - 1; down >= 0 && !blocked; down--) {
      if (game_state.board[x][down] == EMPTY) {
        mask[x][down] = 1;
        can_move = true;
      } else {
        if (isWPiece(game_state.board[x][down]) && game_state.board[x][down] != WKING) {
          mask[x][down] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int right_dir = x + 1; right_dir < 8 && !blocked; right_dir++) {
      if (game_state.board[right_dir][y] == EMPTY) {
        mask[right_dir][y] = 1;
        can_move = true;
      } else {
        if (isWPiece(game_state.board[right_dir][y]) && game_state.board[right_dir][y] != WKING) {
          mask[right_dir][y] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int left_dir = x - 1; left_dir >= 0 && !blocked; left_dir--) {
      if (game_state.board[left_dir][y] == EMPTY) {
        mask[left_dir][y] = 1;
        can_move = true;
      } else {
        if (isWPiece(game_state.board[left_dir][y]) && game_state.board[left_dir][y] != WKING) {
          mask[left_dir][y] = 1;
          can_move = true;
        }
        blocked = true;
      }
    }
  }
  return can_move;
}

bool bishopMoveMask(bool mask[8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  if (isWhite) {
    bool blocked = false;
    for (int i = 1; i < min(8-x,8-y) && !blocked; i ++) {
      if(game_state.board[x+i][y+i] == EMPTY) {
        mask[x+i][y+i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x+i][y+i]) && game_state.board[x+i][y+i] != BKING) {
          mask[x+i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i <= min(x,y) && !blocked; i++) {
      if(game_state.board[x-i][y-i] == EMPTY) {
        mask[x-i][y-i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x-i][y-i]) && game_state.board[x-i][y-i] != BKING) {
          mask[x-i][y-i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(x+1,8-y) && !blocked; i ++) {
      if(game_state.board[x-i][y+i] == EMPTY) {
        mask[x-i][y+i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x-i][y+i]) && game_state.board[x-i][y+i] != BKING) {
          mask[x-i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(8-x,y+1) && !blocked; i++) {
      if(game_state.board[x+i][y-i] == EMPTY) {
        mask[x+i][y-i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x+i][y-i]) && game_state.board[x+i][y-i] != BKING) {
          mask[x+i][y-i] = 1;
        }
        blocked = true;
      }
    }
  }
  else {
    bool blocked = false;
    for (int i = 1; i < min(8-x,8-y) && !blocked; i ++) {
      if(game_state.board[x+i][y+i] == EMPTY) {
        mask[x+i][y+i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x+i][y+i]) && game_state.board[x+i][y+i] != WKING) {
          mask[x+i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i <= min(x,y) && !blocked; i++) {
      if(game_state.board[x-i][y-i] == EMPTY) {
        mask[x-i][y-i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x-i][y-i]) && game_state.board[x-i][y-i] != WKING) {
          mask[x-i][y-i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(x+1,8-y) && !blocked; i ++) {
      if(game_state.board[x-i][y+i] == EMPTY) {
        mask[x-i][y+i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x-i][y+i]) && game_state.board[x-i][y+i] != WKING) {
          mask[x-i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(8-x,y+1) && !blocked; i++) {
      if(game_state.board[x+i][y-i] == EMPTY) {
        mask[x+i][y-i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x+i][y-i]) && game_state.board[x+i][y-i] != WKING) {
          mask[x+i][y-i] = 1;
        }
        blocked = true;
      }
    }
  }
  for(int i = 0; i < 8; i ++) {
    for (int j = 0; j < 8; j ++) {
      if (mask[i][j] == 1) {
        return true;
      }
    }
  }
  return false;
}

bool queenMoveMask(bool (&mask)[8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  if (isWhite) {
    bool blocked = false;
    for (int i = 1; i < min(8-x,8-y) && !blocked; i ++) {
      if(game_state.board[x+i][y+i] == EMPTY) {
        mask[x+i][y+i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x+i][y+i]) && game_state.board[x+i][y+i] != BKING) {
          mask[x+i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i <= min(x,y) && !blocked; i++) {
      if(game_state.board[x-i][y-i] == EMPTY) {
        mask[x-i][y-i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x-i][y-i]) && game_state.board[x-i][y-i] != BKING) {
          mask[x-i][y-i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(x+1,8-y) && !blocked; i ++) {
      if(game_state.board[x-i][y+i] == EMPTY) {
        mask[x-i][y+i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x-i][y+i]) && game_state.board[x-i][y+i] != BKING) {
          mask[x-i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(8-x,y+1) && !blocked; i++) {
      if(game_state.board[x+i][y-i] == EMPTY) {
        mask[x+i][y-i] = 1;
      }
      else {
        if(isBPiece(game_state.board[x+i][y-i]) && game_state.board[x+i][y-i] != BKING) {
          mask[x+i][y-i] = 1;
        }
        blocked = true;
      }
    }
  }
  else {
    bool blocked = false;
    for (int i = 1; i < min(8-x,8-y) && !blocked; i ++) {
      if(game_state.board[x+i][y+i] == EMPTY) {
        mask[x+i][y+i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x+i][y+i]) && game_state.board[x+i][y+i] != WKING) {
          mask[x+i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i <= min(x,y) && !blocked; i++) {
      if(game_state.board[x-i][y-i] == EMPTY) {
        mask[x-i][y-i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x-i][y-i]) && game_state.board[x-i][y-i] != WKING) {
          mask[x-i][y-i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(x+1,8-y) && !blocked; i ++) {
      if(game_state.board[x-i][y+i] == EMPTY) {
        mask[x-i][y+i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x-i][y+i]) && game_state.board[x-i][y+i] != WKING) {
          mask[x-i][y+i] = 1;
        }
        blocked = true;
      }
    }
    blocked = false;
    for(int i = 1; i < min(8-x,y+1) && !blocked; i++) {
      if(game_state.board[x+i][y-i] == EMPTY) {
        mask[x+i][y-i] = 1;
      }
      else {
        if(isWPiece(game_state.board[x+i][y-i]) && game_state.board[x+i][y-i] != WKING) {
          mask[x+i][y-i] = 1;
        }
        blocked = true;
      }
    }
  }
  if (isWhite) {

    bool blocked = false;
    for (int up = y + 1; up < 8 && !blocked; up++) {
      if (game_state.board[x][up] == EMPTY) {
        mask[x][up] = 1;
      } 
      else {
        if (isBPiece(game_state.board[x][up]) && game_state.board[x][up] != BKING) {
          mask[x][up] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int down = y - 1; down >= 0 && !blocked; down--) {
      if (game_state.board[x][down] == EMPTY) {
        mask[x][down] = 1;
      } 
      else {
        if (isBPiece(game_state.board[x][down]) && game_state.board[x][down] != BKING) {
          mask[x][down] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int right_dir = x + 1; right_dir < 8 && !blocked; right_dir++) {
      if (game_state.board[right_dir][y] == EMPTY) {
        mask[right_dir][y] = 1;
      } 
      else {
        if (isBPiece(game_state.board[right_dir][y]) && game_state.board[right_dir][y] != BKING) {
          mask[right_dir][y] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int left_dir = x - 1; left_dir >= 0 && !blocked; left_dir--) {
      if (game_state.board[left_dir][y] == EMPTY) {
        mask[left_dir][y] = 1;
      } 
      else {
        if (isBPiece(game_state.board[left_dir][y]) && game_state.board[left_dir][y] != BKING) {
          mask[left_dir][y] = 1;
        }
        blocked = true;
      }
    }
  } 
  else {
    bool blocked = false;
    for (int up = y + 1; up < 8 && !blocked; up++) {
      if (game_state.board[x][up] == EMPTY) {
        mask[x][up] = 1;
      } 
      else {
        if (isWPiece(game_state.board[x][up]) && game_state.board[x][up] != WKING) {
          mask[x][up] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int down = y - 1; down >= 0 && !blocked; down--) {
      if (game_state.board[x][down] == EMPTY) {
        mask[x][down] = 1;
      } 
      else {
        if (isWPiece(game_state.board[x][down]) && game_state.board[x][down] != WKING) {
          mask[x][down] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int right_dir = x + 1; right_dir < 8 && !blocked; right_dir++) {
      if (game_state.board[right_dir][y] == EMPTY) {
        mask[right_dir][y] = 1;
      } 
      else {
        if (isWPiece(game_state.board[right_dir][y]) && game_state.board[right_dir][y] != WKING) {
          mask[right_dir][y] = 1;
        }
        blocked = true;
      }
    }

    blocked = false;
    for (int left_dir = x - 1; left_dir >= 0 && !blocked; left_dir--) {
      if (game_state.board[left_dir][y] == EMPTY) {
        mask[left_dir][y] = 1;
      } 
      else {
        if (isWPiece(game_state.board[left_dir][y]) && game_state.board[left_dir][y] != WKING) {
          mask[left_dir][y] = 1;
        }
        blocked = true;
      }
    }
  }
  for(int i = 0; i < 8; i ++) {
    for (int j = 0; j < 8; j ++) {
      if (mask[i][j] == 1) {
        return true;
      }
    }
  }
  return false;
}

bool isSquareAttacked(int targetX, int targetY, bool byWhite, GameState & game_state) {
  bool tempMask[8][8];

  for (int x = 0; x < 8; x++) {
    for (int y = 0; y < 8; y++) {
      int piece = game_state.board[x][y];
      if(byWhite) {
        if (piece == WPAWN) {
          if ((x+1 == targetX && y + 1 == targetY) || x-1 == targetX && y+1 == targetY) {
            return true;
          }
        }
        else if (piece == WKNIGHT) {
          knightMoveMask(tempMask, x, y, true, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == WBISHOP) {
          bishopMoveMask(tempMask, x, y, true, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == WROOK) {
          rookMoveMask(tempMask, x, y, true, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == WQUEEN) {
          queenMoveMask(tempMask, x, y, true, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == WKING) {
          int kingMoves[8][2] = {{x+1,y+1}, {x+1,y}, {x+1,y-1}, {x,y-1}, {x-1,y-1}, {x-1,y}, {x-1,y+1}, {x, y+1}};
          for (int i = 0; i < 8;i ++) {
            if (kingMoves[i][0] == targetX && kingMoves[i][1] == targetY) {
              return true;
            }
          }
        }
      }
      else {
        if (piece == BPAWN) {
          if ((x+1 == targetX && y - 1 == targetY) || x-1 == targetX && y - 1 == targetY) {
            return true;
          }
        }
        else if (piece == BKNIGHT) {
          knightMoveMask(tempMask, x, y, false, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == BBISHOP) {
          bishopMoveMask(tempMask, x, y, false, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == BROOK) {
          rookMoveMask(tempMask, x, y, false, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == BQUEEN) {
          queenMoveMask(tempMask, x, y, false, game_state);
          if(tempMask[targetX][targetY] == 1) {
            return true;
          }
        }
        else if (piece == BKING) {
          int kingMoves[8][2] = {{x+1,y+1}, {x+1,y}, {x+1,y-1}, {x,y-1}, {x-1,y-1}, {x-1,y}, {x-1,y+1}, {x, y+1}};
          for (int i = 0; i < 8;i ++) {
            if (kingMoves[i][0] == targetX && kingMoves[i][1] == targetY) {
              return true;
            }
          }
        }
      }
    }
  }

  return false;
}

//we are not accounting the case where a king can't take a protected piece and whatever edge cases.
bool kingMoveMask(bool mask[8][8], int x, int y, bool isWhite, GameState & game_state) {
  resetMask(mask);
  int kingMoves[8][2] = {{x+1,y+1}, {x+1,y}, {x+1,y-1}, {x,y-1}, {x-1,y-1}, {x-1,y}, {x-1,y+1}, {x, y+1}};
  for (int i = 0; i < 8; i++) {
    int moveX = kingMoves[i][0];
    int moveY = kingMoves[i][1];
    if(moveX >= 0 && moveY >= 0 && moveX < 8 && moveY < 8) {
      if (isWhite) {
        if ((game_state.board[moveX][moveY] == EMPTY || (isBPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != BKING)) && !isSquareAttacked(moveX, moveY, !isWhite, game_state)) {
          mask[moveX][moveY] = 1;
        }
      }
      else {
        if ((game_state.board[moveX][moveY] == EMPTY || (isWPiece(game_state.board[moveX][moveY]) && game_state.board[moveX][moveY] != WKING)) && !isSquareAttacked(moveX, moveY, !isWhite, game_state)) {
          mask[moveX][moveY] = 1;
        }
      }
    }
  }
  for (int k = 0; k < 8; k ++) {
    for(int o = 0; o < 8; o ++) {
      if(mask[k][o] == 1) {
        return true;
      }
    }
  }
  return false;
}


void calibrate_pos() {
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print("Position the claw above");
  Brain.Screen.setCursor(2, 1);
  Brain.Screen.print("the black square closest");
  Brain.Screen.setCursor(3, 1);
  Brain.Screen.print("to the right of the gantry");
  Brain.Screen.setCursor(4, 1);
  Brain.Screen.print("with the controller.");
  Brain.Screen.setCursor(5, 1);
  Brain.Screen.print("When done, press ✓.");

  // Wait for check to be pressed
  while (!Brain.buttonCheck.pressing()) {}
  while (Brain.buttonCheck.pressing()) {}

  GantryX.resetPosition();
  GantryY.resetPosition();
  GantryZ.resetPosition();
}


// FUNCTIONS FOR BOARD STATE

bool is_square_occupied(int row_i, int col_i);

bool check_if_moved(GameState & game_state, int piece, bool isWhite, int row_i, int col_i, bool mask[8][8]) {
  // If piece moved
  bool found_move = false;
  if (!is_square_occupied(row_i, col_i)) {
    // Check possible end locations
    for (int possible_col_i; possible_col_i < 8 && !found_move; possible_col_i++) {
      for (int possible_row_i; possible_row_i < 8 && !found_move; possible_row_i++) {
        if (mask[possible_row_i][possible_col_i] == true) {
          // If possible was EMPTY, check if occupied
          int num_edge_cases = 0;
          // string edge_cases[8];
          if (game_state.board[possible_row_i][possible_col_i] == EMPTY) {
            if(is_square_occupied(possible_row_i, possible_col_i)) {
              found_move = true;
              game_state.board[row_i][col_i] = EMPTY;
              game_state.board[possible_row_i][possible_col_i] = piece;
            }
          } else {
            continue;
          }
        }
      }
    }
  }
  return found_move;
}

Move get_next_move(GameState & game_state);


// FUNCTIONS FOR GAME STATE

void setup_game(GameState &game_state) {
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 1);
  Brain.Screen.print("Click the Touch LED to start the game!.");
}


void offset(bool to_detect) {
  if (to_detect) {
    float starting_z = GantryZ.position(turns);
    GantryZ.spin(forward, 20, percent);
    while ((GantryZ.position(turns) - starting_z) < (zTurnsPerSquare / 2 + 0.3)) {}
    GantryZ.stop();
  } else {
    float starting_z = GantryZ.position(turns);
    GantryZ.spin(reverse, 20, percent);
    while (starting_z - (GantryZ.position(turns)) < (zTurnsPerSquare / 2 + 0.3)) {}
    GantryZ.stop();
    wait(1, seconds);
  }
}

bool detect_piece() {
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1,1);
  Brain.Screen.print("detecting");
  bool detected = false;

  float starting_y = GantryY.position(turns);

  GantryY.spin(forward, 10, percent);
  while (!Bumper10.pressing() && ((GantryY.position(turns) - starting_y) < 1.9)) {}
  GantryY.stop();

  if (Bumper10.pressing()) {
    detected = true;
  } else {
    timer tim;
    tim.clear();
    while (tim.time(seconds) < 1) {
      if (Bumper10.pressing()) {
        detected = true;
      }
    }
  }

  Brain.Screen.setCursor(2,1);
  Brain.Screen.print("%d", detected);


  GantryY.spin(reverse, 20, percent);
  while (GantryY.position(turns) >= starting_y) {}
  GantryY.stop();

  return detected;
}

void grab_piece(int piece){

  float depth = grabDepth[piece];
  Claw.spin(forward, cSpeed[piece], percent);
  float startPos = GantryY.position(turns);
  GantryY.spin(forward, yGantrySpeed, percent);
  while (abs(GantryY.position(turns) - startPos) < depth) {
  }
  GantryY.stop(brake);
  Claw.stop();
  float lowPos = GantryY.position(turns);
  GantryY.spin(reverse, yGantrySpeed, percent);
  while (abs(GantryY.position(turns) - lowPos) < depth) {
  }
  GantryY.stop(brake);
}

void release_piece(int piece) {
  float depth = grabDepth[piece];
  float startPos = GantryY.position(turns);
  GantryY.spin(forward, yGantrySpeed, percent);
  while (abs(GantryY.position(turns) - startPos) < depth) {
  }
  GantryY.stop(brake);
  Claw.spin(forward, cSpeed[piece], percent);
  wait(2.5, seconds);
  float lowPos = GantryY.position(turns);
  GantryY.spin(reverse, yGantrySpeed, percent);
  while (abs(GantryY.position(turns) - lowPos) < depth) {
  }
  GantryY.stop(brake);
  Claw.stop();
}
void moveRaw(
  motor &motorX,
  motor &motorZ,
  int currX,
  int currY,
  int x,
  int y
){
  // arguments are in x, y for board position. Convert to x, z for gantry
  float turnsX = xTurnsPerSquare * (x - currX);
  float turnsZ = zTurnsPerSquare * (y - currY);
  float targetX = motorX.position(turns) + turnsX;
  float targetZ = motorZ.position(turns) + turnsZ;

  if (currX > 4) {
    if (currX < x) motorX.spin(forward, xGantrySpeed + 0.1, percent);
    else motorX.spin(reverse, xGantrySpeed, percent);
  } else {
    if (currX < x) motorX.spin(forward, xGantrySpeed, percent);
    else motorX.spin(reverse, xGantrySpeed, percent);
  }

  while (
    ((currX < x) && (motorX.position(turns) < targetX)) ||
    ((currX > x) && (motorX.position(turns) > targetX))
  ){}
  motorX.stop(brake);

  if (currY < y) motorZ.spin(forward, zGantrySpeed, percent);
  else motorZ.spin(reverse, zGantrySpeed, percent);

  while (
    ((currY < y) && (motorZ.position(turns) < targetZ)) ||
    ((currY > y) && (motorZ.position(turns) > targetZ))
  ){}
  motorZ.stop(brake);
}

void moveToSquare(
  motor &motorX,
  motor & motorZ,
  int currX,
  int currY,
  int x,
  int y
){
  // this function is a proxy for moveRaw, because we found that moving one square at a time is more accurate
  if (currY > y) {
    while (currY > y) {
      moveRaw(motorX, motorZ, currX, currY, currX, currY - 1);
      currY -= 1;
      wait(0.3, seconds);
    }
  }else{
    while (currY < y) {
      moveRaw(motorX, motorZ, currX, currY, currX, currY + 1);
      currY += 1;
      wait(0.3, seconds);
    }
  }
  if (currX > x){
    while(currX > x) {
      moveRaw(motorX, motorZ, currX, currY, currX - 1, currY);
      currX -= 1;
      wait(0.3, seconds);
    }
  } else {
    while (currX < x) {
      moveRaw(motorX, motorZ, currX, currY, currX + 1, currY);
      currX += 1;
      wait(0.3, seconds);
    }
  }
}

bool is_square_occupied(int row_i, int col_i, int &curr_x, int &curr_y) {
  moveToSquare(GantryX, GantryZ, curr_x, curr_y, row_i, col_i);
  curr_x = row_i;
  curr_y = col_i;
  bool detected = detect_piece();

  return detected;
}


bool check_if_moved(GameState &game_state, int piece, bool isWhite, int row_i, int col_i, bool mask[8][8], Move &move,
                    int &curr_x, int &curr_y) {
  bool found_move = false;

  int edge_case_i = 0;
  int edge_initial_row[8] = {0};
  int edge_initial_col[8] = {0};
  int edge_end_row[8] = {0};
  int edge_end_col[8] = {0};

  // Check that piece is gone
  Brain.Screen.setCursor(5,1);
  Brain.Screen.print("%d:%d to %d:%d", curr_x, curr_y, row_i, col_i);

  if (!is_square_occupied(row_i, col_i, curr_x, curr_y)) {
    // Check possible end locations
    for (int possible_col_i = 0; possible_col_i < 8 && !found_move; possible_col_i++) {
      for (int possible_row_i = 0; possible_row_i < 8 && !found_move; possible_row_i++) {
        if (mask[possible_row_i][possible_col_i] == true) {
          // If this is a possible move and used to be EMPTY, check if occupied
          if (game_state.board[possible_row_i][possible_col_i] == EMPTY) {
            if (is_square_occupied(possible_row_i, possible_col_i, curr_x, curr_y)) {
              game_state.board[row_i][col_i] = EMPTY;
              game_state.board[possible_row_i][possible_col_i] = piece;
              move.piece = piece;
              move.initial_x = row_i;
              move.initial_y = col_i;
              move.final_x = possible_row_i;
              move.final_y = possible_col_i;
              found_move = true;
            }
          } else {
            // Add edge cases to list
            edge_initial_row[edge_case_i] = row_i;
            edge_initial_col[edge_case_i] = col_i;
            edge_end_row[edge_case_i] = possible_row_i;
            edge_end_col[edge_case_i] = possible_col_i;
            edge_case_i++;
            continue;
          }
        }
      }
    }
  }
  if (found_move) {
    return found_move;
  }
  // If only edge cases were found
  if (edge_case_i > 0) {
    // Display edge cases on vex screen
    Brain.Screen.clearScreen();
    int selected_case = 0;
    // Select an edge case
    while (!Brain.buttonCheck.pressing()) {
      for (int line_i = 0; line_i < edge_case_i; line_i++) {
        Brain.Screen.setCursor(line_i, 1);
        if (line_i == selected_case) {
          Brain.Screen.print("> %u %u to %u %u", edge_initial_row[line_i], edge_initial_col[line_i], edge_end_row[line_i], edge_end_col[line_i]);
        } else {
          Brain.Screen.print("%u %u to %u %u", edge_initial_row[line_i], edge_initial_col[line_i], edge_end_row[line_i], edge_end_col[line_i]);
        }
      }
      if (Brain.buttonDown.pressing()) {
        while (Brain.buttonDown.pressing()) {}
        if (selected_case + 1 < edge_case_i) {
          selected_case++;
        }
      }
      if (Brain.buttonUp.pressing()) {
        while (Brain.buttonUp.pressing()) {}
        if (selected_case - 1 >= 0) {
          selected_case--;
        }
      }
    }

    // Set move to correct edge case
    move.piece = piece;
    move.initial_x = edge_initial_row[selected_case];
    move.initial_y = edge_initial_col[selected_case];
    move.final_x = edge_end_row[selected_case];
    move.final_y = edge_end_row[selected_case];
    found_move = true;
  }
  return found_move;
}


Move scan_board(GameState &game_state, int &curr_x, int &curr_y) {
  bool mask[8][8];
  bool found_move = false;
  Move move;

  resetMask(mask);

  Brain.Screen.clearScreen();

  for (int row_i = 7; (row_i >= 0) && (!found_move); row_i--) {
    for (int col_i = 7; (col_i >= 0) && (!found_move); col_i--) {
      if (game_state.board[row_i][col_i] != EMPTY) {
        int piece = game_state.board[row_i][col_i];
        bool isWhite = isWPiece(piece);
        bool can_move = false;

        if (isWhite) {
          if (piece == WPAWN) {
            can_move = pawnMoveMask(mask, row_i, col_i, isWhite, game_state);
          } else if (piece == WKNIGHT) {
            can_move = knightMoveMask(mask, row_i, col_i, isWhite, game_state);
          } else if (piece == WBISHOP) {
            can_move = bishopMoveMask(mask, row_i, col_i, isWhite, game_state);
          } else if (piece == WROOK) {
            can_move = rookMoveMask(mask, row_i, col_i, isWhite, game_state);
          } else if (piece == WQUEEN) {
            can_move = queenMoveMask(mask, row_i, col_i, isWhite, game_state);
          } else if (piece == WKING) {
            can_move = kingMoveMask(mask, row_i, col_i, isWhite, game_state);
          }
          if (can_move) {
            found_move = check_if_moved(game_state, piece, isWhite, row_i, col_i, mask, move, curr_x, curr_y);
          }
        }
      }
    }
  }
  return move;
}

int select_piece_for_grab_n_release(int piece) {
  if (piece == WPAWN || piece == BPAWN) {
    return 1;
  } else if (piece == WROOK || piece == BROOK) {
    return 2;
  } else if (piece == WKNIGHT || piece == BKNIGHT) {
    return 3;
  } else if (piece == WBISHOP || piece == BBISHOP) {
    return 4;
  } else if (piece == WQUEEN || piece == BQUEEN) {
    return 5;
  } else {
    return 6;
  }
}

void move_piece(Move move, int &curr_x, int &curr_y) {
  // Move to piece & grab
  moveToSquare(GantryX, GantryZ, curr_x, curr_y, move.initial_x, move.initial_y);
  grab_piece(select_piece_for_grab_n_release(move.piece));

  // Move piece & release
  moveToSquare(GantryX, GantryZ, move.initial_x, move.initial_y, move.final_x, move.final_y);
  release_piece(select_piece_for_grab_n_release(move.piece));

  curr_x = move.final_x;
  curr_y = move.final_y;
}

bool check_touchled(float time) {
  // Exit if TouchLED is pressed for 3 seconds
  TouchS.on(purple);
  if (TouchS.pressing()) {
    timer tim;
    tim.reset();
    while ((tim.time(seconds) < time) && TouchS.pressing()) {
    }
    if (TouchS.pressing()) {
      return true;
    }
  }
  return false;
}

void clean_exit(int &curr_x, int &curr_y) {
  moveToSquare(GantryX, GantryZ, curr_x, curr_y, 7, 7);
  curr_x = 7;
  curr_y = 7;
}


int main() {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  chess_init();
  // Begin project code

  GameState game_state;

  TouchS.on(white);
  calibrate_pos();

  TouchS.on(cyan);
  setup_game(game_state);

  bool game_loop = true;

  int curr_x = 7;
  int curr_y = 7;

  char movePlayed[5];
  char robotMove[5];


  while (game_loop) {
    TouchS.on(green);
    while (!TouchS.pressing()) {
    }
    while (TouchS.pressing()) {}

    TouchS.on(red);

    moveToSquare(GantryX, GantryZ, curr_x, curr_y, 7, 6);
    curr_x = 7;
    curr_y = 6;

    offset(true);
    Move move = scan_board(game_state, curr_x, curr_y);
    offset(false);

    if (compute_next_move(movePlayed, robotMove, move, game_state)) {
      // Play robot move
      move_piece(move, curr_x, curr_y);
    } else {
      Brain.Screen.setCursor(5,1);
      Brain.Screen.print("Error calculating move");
    }

    game_loop = !(check_touchled(3));
  }
  clean_exit(curr_x, curr_y);
  wait(60, seconds);
}