#include <iostream>  //  add powerups
#include <unistd.h>  //  add HP
#include <stdlib.h>  //  Fix monsters
#include <iomanip>
#include <cmath>
using namespace std;

void LeaveGame(){
    system("clear");
    cout<<"\033[F";
    cout<<"|---------------------------------------|"<<endl;
    cout<<"|              game  over!              |"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|          {you left the game}          |"<<endl;
    cout<<"|---------------------------------------|"<<endl;
}

int main(){
    start:
    long long x=15,y=72,px=1,py=1,px2=1,py2=1,xholder,pause=0,lvl=0,p2death,p2jam=0,PlayerHP= 5;
    string go,Sgo,pausemenu="menu",player="+",top="-",right="}",bottom="-",left="{",bombnormal="o",bombexploding="X",block="#";

    // settings

    settings:
    system("clear");
    cout<<endl;
    cout<<"|---------------[creating new world]---------------|"<<endl;
    cout<<"|     (Choose a letter to change its settings)     |"<<endl;
    cout<<"|                                                  |"<<endl;
    cout<<"|   [x]  to change x level                  ("<<x          <<")   |"<<endl;
    cout<<"|   [y]  to change y level                  ("<<y          <<")";
    if(y/10==0){cout<<"    |"<<endl;}
    else if(y/100==0){cout<<"   |"<<endl;}
    else if(y/1000==0){cout<<"  |"<<endl;}
    cout<<"|   [p]  to change how you look             ("<<player    <<")    |"<<endl;
    cout<<"|   [t]  to change top layer                ("<<top       <<")    |"<<endl;
    cout<<"|   [r]  to change right layer              ("<<right     <<")    |"<<endl;
    cout<<"|   [b]  to change bottom layer             ("<<bottom    <<")    |"<<endl;
    cout<<"|   [l]  to change left layer               ("<<left      <<")    |"<<endl;
    cout<<"|   [o]  to change normal bomb midair       ("<<bombnormal<<")    |"<<endl;
    cout<<"|   [d]  to change bomb while exploding     ("<<bombexploding<<")    |"<<endl;
    cout<<"|   [v]  to change how blocks look          ("<<block     <<")    |"<<endl;
    cout<<"|                                                  |"<<endl;
    cout<<"|        are these sittings okey?  [yes/no]        |"<<endl;
    cout<<"|                                                  |"<<endl;
    cout<<"|--------------------------------------------------|"<<endl;
    cout<<"|                       <   >                      |"<<endl<<"\033[F";
    cout<<"|                       <";
    cin>>Sgo;

    if(Sgo=="x"){
        system("clear");
        cout<<"|-------------------[changing x]-------------------|"<<endl;
        cout<<"|               choose the new hight               |"<<endl;
        cout<<"|                (with a max of 15)                |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>x;
        goto settings;
    }
    else if(Sgo=="y"){
        system("clear");
        cout<<"|-------------------[changing y]-------------------|"<<endl;
        cout<<"|              choose the  new whidth              |"<<endl;
        cout<<"|                (with a max of 151)               |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>y;
        goto settings;
    }
    else if(Sgo=="p"){
        system("clear");
        cout<<"|-----------------[changing player]----------------|"<<endl;
        cout<<"|                choose how  you look              |"<<endl;
        cout<<"|                (only one charecter)              |"<<endl;
        cout<<"|                                                  |"<<endl;
        cout<<"|  >   +   for build powerup                       |"<<endl;
        cout<<"|  >   g   for combat powerup                      |"<<endl;
        cout<<"|  >   1   for multiplayer powerup                 |"<<endl;
        cout<<"|                                                  |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>player;
        goto settings;
    }
    else if(Sgo=="t"){
        system("clear");
        cout<<"|---------------[changing top layer]---------------|"<<endl;
        cout<<"|                choose a new skin                 |"<<endl;
        cout<<"|               (only one charecter)               |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>top;
        goto settings;
    }
    else if(Sgo=="r"){
        system("clear");
        cout<<"|--------------[changing right layer]--------------|"<<endl;
        cout<<"|                choose a new skin                 |"<<endl;
        cout<<"|               (only one charecter)               |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>right;
        goto settings;
    }
    else if(Sgo=="b"){
        system("clear");
        cout<<"|--------------[changing bottom layer]-------------|"<<endl;
        cout<<"|                choose a new skin                 |"<<endl;
        cout<<"|               (only one charecter)               |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>bottom;
        goto settings;
    }
    else if(Sgo=="l"){
        system("clear");
        cout<<"|---------------[changing left layer]--------------|"<<endl;
        cout<<"|                 choose a new skin                |"<<endl;
        cout<<"|                (only one charecter)              |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>left;
        goto settings;
    }
    else if(Sgo=="o"){
        system("clear");
        cout<<"|---------------[changing bomb midair]-------------|"<<endl;
        cout<<"|                 choose a new skin                |"<<endl;
        cout<<"|                (only one charecter)              |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>bombnormal;
        goto settings;
    }
    else if(Sgo=="d"){
        system("clear");
        cout<<"|--------------[changing bomb expoding]------------|"<<endl;
        cout<<"|                 choose a new skin                |"<<endl;
        cout<<"|                (only one charecter)              |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>bombexploding;
        goto settings;
    }
    else if(Sgo=="v"){
        system("clear");
        cout<<"|--------------[changing block shape]--------------|"<<endl;
        cout<<"|              choose the  new blocks              |"<<endl;
        cout<<"|                (only one charecter)              |"<<endl;
        cout<<"|--------------------------------------------------|"<<endl;
        cout<<"|                       <   >                      |"<<endl<<"\033[F";
        cout<<"|                       <";
        cin>>block;
        goto settings;
    }
    else if(Sgo=="no"){goto settings;}
    else if(Sgo=="yes"){}
    else{
        cout<<"I don't understand, try again.";
        goto settings;
    }

    xholder=x;
    long long graph[x][y],blocks[x][y],bombz[x][y],mon[x][y];
    px=x/2+ 1;
    if(y%2==0){py=y/2+ 1;}
    else{py=y/2;}
    px2=px;
    py2=py- 8;
    for(long long i=0;i<x;i++){
        for(long long j=0;j<y;j++){
            bombz[i][j]=0;
            mon[i][j]=0;
        }
    }

    // frame handler
    nextframe:
    system("clear");

    //pause menu   -------
    while(pause==1){
        system("clear");
        if(pausemenu=="menu"){
            cout<<endl;
            cout<<"|----------------------------------------|"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|              {game paused}             |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|  [continue (p)]        [  help (h)  ]  |"<<endl;
            cout<<"|  [ credits (c)]        [sittings (s)]  |"<<endl;
            cout<<"|  [ restart (r)]        [exit game(t)]  |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|----------------------------------------|"<<endl;
            cout<<"|                   < >                  |"<<endl<<"\033[F";
            cout<<"|                   <";
        }
        if(pausemenu=="help"){
            cout<<endl;
            cout<<"|----------------------------------------|----------------------------------------|"<<endl;
            cout<<"|                                        |                                        |"<<endl;
            cout<<"|               {game help}              |               {game help}              |"<<endl;
            cout<<"|                                        |                                        |"<<endl;
            cout<<"|  >     <w,a,s,d> to move player1       |  >   for any help or suggestions,      |"<<endl;
            cout<<"|  >     <i,j,k,l> to move player2       |      please contact clickednebula3     |"<<endl;
            cout<<"|  >    double use a key to sprint       |                                        |"<<endl;
            cout<<"|  >  you can use two keys at a time     |                                        |"<<endl;
            cout<<"|  ------------------------------------  |                                        |"<<endl;
            cout<<"|  >   <q + move key> to throw bomb      |                                        |"<<endl;
            cout<<"|  >    a bomb can destroy blocks        |                                        |"<<endl;
            cout<<"|  ------------------------------------  |                                        |"<<endl;
            cout<<"|  >    <[,]> to place/remove blocks     |                                        |"<<endl;
            cout<<"|  >  add a move key to set directions   |                                        |"<<endl;
            cout<<"|  >       <p> to pause/unpause          |                                        |"<<endl;
            cout<<"|  ------------------------------------  |                                        |"<<endl;
            cout<<"|                page 1/2                |                page 2/2                |"<<endl;
            cout<<"|                       [continue (p)]       [  help (h)  ]                       |"<<endl;
            cout<<"|                       [ credits (c)]       [sittings (s)]                       |"<<endl;
            cout<<"|                       [ restart (r)]       [exit game(t)]                       |"<<endl;
            cout<<"|                                   [ back (b)]                                   |"<<endl;
            cout<<"|----------------------------------------|----------------------------------------|"<<endl;
            cout<<"|                                       < >                                       |"<<endl<<"\033[F";
            cout<<"|                                       <";
        }
        if(pausemenu=="credits"){
            cout<<endl;
            cout<<"|----------------------------------------|"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|             {game credits}             |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|             [main creator]             |"<<endl;
            cout<<"|     clickednebula3#4710    (discord)   |"<<endl;
            cout<<"|            -Abdullah Anas Alsalman     |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|                                        |"<<endl;
            cout<<"|  [continue (p)]        [  help (h)  ]  |"<<endl;
            cout<<"|  [ credits (c)]        [sittings (s)]  |"<<endl;
            cout<<"|  [ restart (r)]        [exit game(t)]  |"<<endl;
            cout<<"|               [back (b)]               |"<<endl;
            cout<<"|----------------------------------------|"<<endl;
            cout<<"|                   < >                  |"<<endl<<"\033[F";
            cout<<"|                   <";
        }
        cin>>go;
        if(go=="p"){pause=0;}
        if(go=="b"){pausemenu="menu";}
        if(go=="h"){pausemenu="help";}
        if(go=="c"){pausemenu="credits";}
        if(go=="t"){LeaveGame();
        return 0;}
        if(go=="r"){goto start;}
        if(go=="s"){goto settings;}
    }
    //pause menu   -------

    //monsters -------
    if(lvl%25==0&&lvl!=0){
        if(y%2==0){mon[1][y- 1]=1;}
        else{mon[1][y]=1;}
    }
    /*
    for(long long X=x;X>=0;X--){
        for(long long Y=1;Y<=y;Y++){
            if(mon[X][Y]==1){
                if(px>X){
                    if(py>Y){mon[X+ 1][Y+ 2]==2;
                    mon[X][Y]=0;}
                    else if(py<Y){mon[X+ 1][Y- 2]==2;
                    mon[X][Y]=0;}
                    else{mon[X+ 1][Y]==2;
                    mon[X][Y]=0;}
                }
                else if(px<X){
                    if(py>Y){mon[X- 1][Y+ 2]==2;
                        mon[X][Y]=0;}
                    else if(py<Y){mon[X- 1][Y- 2]==2;
                        mon[X][Y]=0;}
                    else{mon[X- 1][Y]==2;
                        mon[X][Y]=0;}
                }
                else{
                    if(py>Y){mon[X][Y+ 2]==2;
                        mon[X][Y]=0;}
                    else if(py<Y){mon[X][Y- 2]==2;
                        mon[X][Y]=0;}
                }
            }
        }
    }
    for(long long X=x;X>=0;X--){
        for(long long Y=1;Y<=y;Y++){
            if(mon[X][Y]==2){
                mon[X][Y]==1;
            }
        }
    }
    */
    //monsters -------

    // terrain ---------------------------------------------- terrain
    cout<<endl<<left;
    for(long long i=1;i<=y;i++){cout<<top;}
    cout<<right;

    while(x>0){
        cout<<endl<<left;
        for(long long i=1;i<=y;i++){
            //------------------------(terrain editor)------------------------
            if (px ==x&&py ==i ){
                if(bombz[px][py]!=0){PlayerHP--;}
                if(mon[px][py] == 1){PlayerHP--;}
                cout<<player;
                continue;
            }
            else if (px2==x&&py2==i ){
                if(player=="1"){
                    if(bombz[px2][py2]!=0){
                        px2=1;
                        py2=1;
                        p2death=lvl;
                        p2jam=1;
                        cout<<bombexploding;
                        bombz[x][i]=0;
                        continue;
                    }
                    if(mon[px2][py2]==1){
                        px2=1;
                        py2=1;
                        p2death=lvl;
                        p2jam=1;
                        cout<<bombexploding;
                        continue;
                    }
                    cout<<"2";
                    continue;
                }
            }
            else if (bombz[x][i]!=0 ){
                if(blocks[x][i]==1){
                    blocks[x][i]=0;
                    bombz[x][i]=0;
                    cout<<bombexploding;
                    continue;
                }
                if(mon[x][i]==1){
                    mon[x][i]==0;
                    bombz[x][i]==0;
                    cout<<bombexploding;
                    continue;
                }
                cout<<bombnormal;
                if(bombz[x][i]==1){
                    bombz[x][i]=0;
                    bombz[x+ 1][i]=1;
                }
                if(bombz[x][i]==2){
                    bombz[x][i]=0;
                    bombz[x][i+ 2]=2;
                }
                if(bombz[x][i]==3){
                    bombz[x][i]=0;
                    bombz[x- 1][i]=3;
                }
                if(bombz[x][i]==4){
                    bombz[x][i]=0;
                    bombz[x][i- 2]=4;
                }
                continue;
            }
            else if (mon  [x][i]!=0 ){
                cout<<"*";
                continue;
            }
            else if (blocks[x][i]==1){
                cout<<block;
                continue;
            }
            //------------------------(terrain editor)------------------------
            cout<<" ";
        }
        if(x>2){cout<<right;}
        else{cout<<"<";}
        x--;
    }
    x=xholder;

    if(PlayerHP <= 0){
        return 0;
    }

    cout<<endl<<left;
    for(long long i=1;i<=y;i++){cout<<bottom;}
    cout<<right<<endl;

    // options

    cout<<"move around with (w,a,s,d/i,j,k,l) keys"<<endl;
    cout<<"place and remove blocks with ([,]+move key) keys"<<endl;
    cout<<"throw a bomb with(q + move key)"<<endl;
    cout<<"pause with (p) | use powerup (e)"<<endl;
    cout<<"What should i do?  <__________>"<<endl;
    cout<<"(click enter afterwards)"<<"\033[F"<<"What should i do?  <";
    getline(cin, go);

    // functions (directions)
    if(1==1){
        //------------------------  {normal}
        if(go[0]!='[' && go[0]!=']' && go[0]!= 'q'){
            for(long long i=0; i < 2; i++){
                if(go[i]=='w'){px++;}
                if(go[i]=='a'){py-=2;}
                if(go[i]=='s'){px--;}
                if(go[i]=='d'){py+=2;}
            }
        }
    }
    // functions2(directions)
    if(p2jam==0){
        if(2==2){
        //------------------------  {player 2 normal}
            if(go[0]!='[' && go[0]!=']' && go[0]!='q'){
                for(long long i=0; i < 2; i++){
                    if(go[i]=='i'){px2++;}
                    if(go[i]=='l'){py2=py2+ 2;}
                    if(go[i]=='k'){px2--;}
                    if(go[i]=='j'){py2=py2- 2;}
                }
            }
        }
    }
    else{cout<<"p2 died";}
    if(lvl>p2death+ 4){
        p2jam=0;
    }

    // functions (blocks)

    if(go[0]=='['){
        for(long long i=1; i < 3; i++){
            if(go[i]=='w'){blocks[px+ 1][py]=1;}
            else if(go[i]=='a'){blocks[px][py- 2]=1;}
            else if(go[i]=='s'){blocks[px- 1][py]=1;}
            else if(go[i]=='d'){blocks[px][py+ 2]=1;}
            else{
                if(player=="+"){
                    blocks[px+ 1][py+ 2]=1;
                    blocks[px+ 1][py]=1;
                    blocks[px+ 1][py- 2]=1;
                    blocks[px][py+ 2]=1;
                    blocks[px][py- 2]=1;
                    blocks[px- 1][py+ 2]=1;
                    blocks[px- 1][py]=1;
                    blocks[px- 1][py- 2]=1;
                }
                blocks[px][py]=1;
            }
        }
    }

    if(go[0]==']'){
        for(long long i=1; i < 3; i++){
            if(go[i]=='w'){blocks[px+ 1][py]=0;}
            else if(go[i]=='a'){blocks[px][py- 2]=0;}
            else if(go[i]=='s'){blocks[px- 1][py]=0;}
            else if(go[i]=='d'){blocks[px][py+ 2]=0;}
            else{blocks[px][py]=0;}
        }
    }

    if(go[0]=='['){
        for(long long i=1; i < 3; i++){
            if(go[i]=='i'){blocks[px2+ 1][py2]=1;}
            else if(go[i]=='j'){blocks[px2][py2- 2]=1;}
            else if(go[i]=='k'){blocks[px2- 1][py2]=1;}
            else if(go[i]=='l'){blocks[px2][py2+ 2]=1;}
            else if(go[i]=='2'){blocks[px2][py2]=1;}
        }
    }

    if(go[0]==']'){
        for(long long i=1; i < 3; i++){
            if(go[i]=='i'){blocks[px2+ 1][py2]=0;}
            else if(go[i]=='j'){blocks[px2][py2- 2]=0;}
            else if(go[i]=='k'){blocks[px2- 1][py2]=0;}
            else if(go[i]=='l'){blocks[px2][py2+ 2]=0;}
            else if(go[i]=='2'){blocks[px2][py2]=0;}
        }
    }

    //    functions (bombz)
    if(go[0]=='q'){
        if(go[1]=='w'){bombz[px+ 1][py]=1;}
        if(go[1]=='d'){bombz[px][py+ 2]=2;}
        if(go[1]=='s'){bombz[px- 1][py]=3;}
        if(go[1]=='a'){bombz[px][py- 2]=4;}

        if(go[1]=='i'){bombz[px2+ 1][py2]=1;}
        if(go[1]=='l'){bombz[px2][py2+ 2]=2;}
        if(go[1]=='k'){bombz[px2- 1][py2]=3;}
        if(go[1]=='j'){bombz[px2][py2- 2]=4;}
    }

    // functions (other)

    if(go=="pause"||go=="p"||go=="pp"){pause=1;}

    if(go=="sans"){cout<<"you\'re going to have a bad time";}

    if(go=="creeper"){goto awwman;}

    // boundries p1

    if(px>x){px=x;
        cout<<"you can't cross boundries";
    }
    if(px<1){px=1;
        cout<<"you can't cross boundries";
    }
    if(py>y){
        cout<<"you can't cross boundries";
        if(y%2==0){py=y- 1;}
        else{py=y;}
    }
    if(py<1){py=1;
        cout<<"you can't cross boundries";
    }

    // boundries p2

    if(px2>x){px2=x;
        cout<<"you can't cross boundries";
    }
    if(px2<1){px2=1;
        cout<<"you can't cross boundries";
    }
    if(py2>y){
        cout<<"you can't cross boundries";
        if(y%2==0){py2=y;}
        else{py2=y- 1;}
    }
    if(py2<1){py2=1;
        cout<<"you can't cross boundries";
    }

    //frame updater

    lvl++;
    cout<<"         [frame: "<<lvl<<" ]  [HP= " <<PlayerHP<<" ]";
    goto nextframe;

    // death scenes

    deathbomb:
    system("clear");
    cout<<"\033[F";
    cout<<"|---------------------------------------|"<<endl;
    cout<<"|              game  over!              |"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|    {you got exploded by your bomb}    |"<<endl;
    cout<<"|---------------------------------------|"<<endl;
    return 0;

    awwman:
    system("clear");
    cout<<"\033[F";
    cout<<"|---------------------------------------|"<<endl;
    cout<<"|              game  over!              |"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|              {aww man!}               |"<<endl;
    cout<<"|---------------------------------------|"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|            # #         # #            |"<<endl;
    cout<<"|            # #         # #            |"<<endl;
    cout<<"|                  # #                  |"<<endl;
    cout<<"|                # # # #                |"<<endl;
    cout<<"|                # # # #                |"<<endl;
    cout<<"|                #     #                |"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|---------------------------------------|"<<endl;
    return 0;

    deathmon:
    system("clear");
    cout<<"\033[F";
    cout<<"|---------------------------------------|"<<endl;
    cout<<"|              game  over!              |"<<endl;
    cout<<"|                                       |"<<endl;
    cout<<"|         {a monster killed you}        |"<<endl;
    cout<<"|---------------------------------------|"<<endl;
    return 0;


    // other stuff
    cout<<"if you see this contact the developer. it should be impossible to.";
}
