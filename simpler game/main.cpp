#include <iostream>
#include <sys/types.h>
#include <iomanip>
#include <stdlib.h>
#include <unistd.h>
#include <sys/fcntl.h>
#include <cmath>
#include <sstream>
#include <conio.h>
#include <string.h>
#include <windows.h>
#include <shellapi.h>
#include <ws2tcpip.h>

using namespace std;
///continue the list
int  client();
int  Server();
int  chat(bool IsServer, SOCKET sock);
int  Online();
int  Online_Hub(bool IsServer, SOCKET sock);

int  RockPaperScissors();
int  Online_RockPaperScissors(bool IsServer, SOCKET sock);

int  Hangman();
int  Online_Hangman(bool IsServer, SOCKET sock);

int  XandO();
int  Online_XandO(bool IsServer, SOCKET sock);
int  XandOIfAnswerIsXorO(char answer);
bool XandOAnyWinner(char answer[9]);
int  XandOScreen(bool Xturn, char answer[9]);

int  Math();
int  MathType(long long type);
int  MathRealAnsw(double a, double b, long long type);

int  Simon();

int  beta();
int  Credits();
int  main();

int client()
{
    cout << "enter the IP: ";
    string ipAddress = "192.168.100.25";
    cin >> ipAddress;
    int port = 54343;
    cout << "and port: ";
    cin >> port;
    cout << "\n";
    cout << "Starting client... ";
    //initialize winsock
    WSAData data;
    WORD ver = MAKEWORD(2, 2);
    int wsResult = WSAStartup(ver, &data);
    if(wsResult != 0)
    {
        cout << "can't start winsock\n";
        cin.ignore();
        WSACleanup();
        return 0;
    }
    cout << "complete!\n";
    cout << "Creating a socket... ";
    //create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == INVALID_SOCKET)
    {
        cout << "Invalid socket\n";
        cin.ignore();
        WSACleanup();
        return 0;
    }
    cout << "complete!\n";
    cout << "Filling hint structure... ";
    //fill in the hint structure
    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(port);
    hint.sin_addr.s_addr = inet_addr(ipAddress.c_str());
    ///inet_pton(AF_INET, ipAddress.c_str(), &hint.sin_addr);
    cout << "complete!\n";
    cout << "Connecting to server... ";
    //connect to server
    int connResult = connect(sock, (sockaddr*)&hint, sizeof(hint));
    if(connResult == SOCKET_ERROR)
    {
        cout << "can't connect to server\n";
        cin.ignore();
        closesocket(sock);
        WSACleanup();
        return 0;
    }
    cout << "complete!\n-------------------------------\n";
    cout << "connected to server " << ipAddress << " on " << port << '\n';
    //loop send and recv data
    Online_Hub(false, sock);
    ///chat(false, sock);
    ///OnlineHangman(false, sock);
    ///OnlineRockPaperScissors(false, sock);
    ///OnlineXandO(false, sock);
    //close down everything
    cin.ignore();
    closesocket(sock);
    WSACleanup();
    return 0;
}

int Server()
{
    int port = 54343;
    cout << "enter port: ";
    cin >> port;
    cout << "Starting server... ";
    // initialize winsock
    WSADATA wsData;
    WORD ver = MAKEWORD(2, 2);
    int ws0k = WSAStartup(ver, &wsData);
    if(ws0k!=0)
    {
        cout << "Can't start winsock\n";
        cin.ignore();
        return 0;
    }
    cout << "complete!\n";
    cout << "Creating a Socket... ";
    // create a socket
    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    if(listening == INVALID_SOCKET)
    {
        cout << "Invalid socket\n";
        cin.ignore();
        return 0;
    }
    cout << "complete!\n";
    cout << "Binding a sokcet to ip and port... ";
    // bind socket to ip and port
    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(port);
    hint.sin_addr.S_un.S_addr = INADDR_ANY;//can use inet_pton
    bind(listening, (sockaddr*)&hint, sizeof(hint));
    cout << "complete!\n";
    cout << "listening... ";
    // tell winsock the socket is for listening
    listen(listening, SOMAXCONN);
    cout << "complete!\n-------------------------------\n";
    ///system("ipconfig");
    cout << "can't get IP" << '\n';
    cout << "and port: " << port << '\n';
    cout << "waiting for connection... ";
    // wait for connection
    sockaddr_in client;
    int clientSize = sizeof(client);

    SOCKET clientSocket = accept(listening, (sockaddr*)&client, &clientSize);
    if(clientSocket == INVALID_SOCKET)
    {
        cout << "client socket is invalid!\n";
        cin.ignore();
        return 0;
    }

    char host[NI_MAXHOST];     //client's remote name
    char service[NI_MAXSERV];  //service (port) the client is on
    ZeroMemory(host, NI_MAXHOST);
    ZeroMemory(service, NI_MAXSERV);

    cout << "complete!\n-------------------------------\n";
    //inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);/// continue the server video
    cout << host << " connected on port " << ntohs(client.sin_port) << "\n";

    // close listening socket
    closesocket(listening);
    // loop: accept and echo message to client
    Online_Hub(true, clientSocket);
    ///chat(true, clientSocket);
    ///OnlineHangman(true, clientSocket);
    ///OnlineRockPaperScissors(true, clientSocket);
    ///OnlineXandO(true, clientSocket);
    // close socket
    closesocket(clientSocket);
    // clean up winsock
    WSACleanup();
    cout << "leaving...\n";
    cin.ignore();
    return 0;

    return 0;
}

int  chat(bool IsServer, SOCKET sock)
{
    cout << "Please only chat during you're turn.\n";
    if(IsServer)
    {
        while(true){
            char buf[4096];
            string userInput;
            ZeroMemory(buf, 4096);
            //wait for client to send data
            int bytesRecieved = recv(sock, buf, 4096, 0);
            if(bytesRecieved == SOCKET_ERROR)
            {
                cout << "error in recv()\n";
                cin.ignore();
                break;
            }
            if(bytesRecieved == 0){
                cout << "client disconnected\n";
                cin.ignore();
                break;
            }
            cout << "client> " << buf << "\n";///do client and finish the thing
            //send data back
            cout << "server: ";
            getline(cin, userInput);
            send(sock, userInput.c_str() /*message*/, userInput.size() + 1/*length of message*/, 0);
        }
    }
    else if(!IsServer)
    {
        while(true)
        {
            char buf[4096];
            string userInput;
            ZeroMemory(buf, 4096);
            //send data
            cout << "Client: ";
            getline(cin, userInput);
            send(sock, userInput.c_str() /*message*/, userInput.size() + 1/*length of message*/, 0);

            int bytesRecieved = recv(sock, buf, 4096, 0);
            if(bytesRecieved == SOCKET_ERROR)
            {
                cout << "error in recv()\n";
                cin.ignore();
                break;
            }
            if(bytesRecieved == 0){
                cout << "client disconnected\n";
                cin.ignore();
                break;
            }
            cout << "Server> " << buf << "\n";
        }
    }
    return 0;
}

int RockPaperScissors(){//the game where you put random words, then apply them to sentences
    char answ, BOT, BOTNum;
    string BOTansw;
    PlaySound("POL-doggo-brothers-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    START:
    cout << "Choose one:\na) rock    b) paper    c) Scissors";
    answ = _getch();
    BOTNum = rand() % 3;
    if(BOTNum == 0){BOT = 'a';}
    if(BOTNum == 1){BOT = 'b';}
    if(BOTNum == 2){BOT = 'c';}
    if(BOTNum == 3){BOT = 'e';}
    if(BOT == 'e'){
        cout << "\nERROR calculating reply\n\n";
        return 0;
    }
    switch(BOTNum){
    case 0:
        BOTansw = "Rock";
        break;
    case 1:
        BOTansw = "Paper";
        break;
    case 2:
        BOTansw = "Scissors";
        break;
    default:
        BOTansw = "ERROR (invalid bot choice)";
        break;
    }
    switch(answ){
    case 'a':
        switch(BOT){
        case 'b':
            goto LOSER;
            break;
        case 'c':
            goto WINNER;
            break;
        default:
            goto out;
        }
        break;
    case 'b':
        switch(BOT){
        case 'c':
            goto LOSER;
            break;
        case 'a':
            goto WINNER;
            break;
        default:
            goto out;
        }
        break;
    case 'c':
        switch(BOT){
        case 'a':
            goto LOSER;
            break;
        case 'b':
            goto WINNER;
            break;
        default:
            goto out;
        }
        break;
    }
    out:
    cout << "\nDraw, try again    bot: " << BOTansw << "\n\n";
    Sleep(1000);
    goto START;
    WINNER:
    cout << "\nYou WON!    bot: " << BOTansw << "\n\n";
    Sleep(1000);
    return 0;
    LOSER:
    //ShellExecute(NULL, "open", "https://youtu.be/dQw4w9WgXcQ", NULL, NULL , SW_SHOWNORMAL);
    system("start https://youtu.be/dQw4w9WgXcQ");
    system("open https://youtu.be/dQw4w9WgXcQ");
    system("xdg-open https://youtu.be/dQw4w9WgXcQ");
    for(long long i=0; i<20; i++){
        PlaySound("hp", NULL, SND_FILENAME|SND_ASYNC); // music
    }
    system("CLS");
    MessageBox( NULL, "and you get rick-rolled for that!", "You lost", MB_OK );
    cout << "\nYou Lost...    bot: " << BOTansw << "\n\n";
    Sleep(10000);
    return 0;
}

int Online_RockPaperScissors(bool IsServer, SOCKET sock){//the game where you put random words, then apply them to sentences
    char answ[1], BOTansw[1];
    string ranked;
    PlaySound("POL-doggo-brothers-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    system("CLS");
    START:
    //prompt for choice
    cout << "Choose one:\na) rock    b) paper    c) Scissors";
    answ[0] = _getch();
    if (IsServer) //server:
    {
        //send() his answer
        send(sock, answ, 1, 0);
        //recv() client's answer
        recv(sock, BOTansw, 1, 0);
    }
    if (!IsServer) //client:
    {
        //recv() server's answer
        recv(sock, BOTansw, 1, 0);
        //send() his answer
        send(sock, answ, 1, 0);
    }
    //calculate winner
    switch(answ[0]){
    case 'a':
        switch(BOTansw[0]){
        case 'b':
            ranked = "lost";
            break;
        case 'c':
            ranked = "won";
            break;
        default:
            ranked = "draw";
        }
        break;
    case 'b':
        switch(BOTansw[0]){
        case 'c':
            ranked = "lost";
            break;
        case 'a':
            ranked = "won";
            break;
        default:
            ranked = "draw";
        }
        break;
    case 'c':
        switch(BOTansw[0]){
        case 'a':
            ranked = "lost";
            break;
        case 'b':
            ranked = "won";
            break;
        default:
            ranked = "draw";
        }
        break;
    }
    //rewards
    if (ranked == "lost")
    {
        cout << "\nYou Lost...    other player: " << BOTansw[0] << "\n\n";
        Sleep(3000);
    }
    else if (ranked == "won")
    {
        cout << "\nYou WON!    other player: " << BOTansw[0] << "\n\n";
        Sleep(3000);
    }
    else
    {
        cout << "\nDraw, try again    other player: " << BOTansw[0] << "\n\n";
        Sleep(3000);
        goto START;
    }
    return 0;
}

int Hangman(){
    bool LoL = false, lOl = false;
    int letters, w=0;
    cout << "how many letters?\n--{";
    cin >> letters;
    char word[letters];
    char answ[letters];
    char guess[255];
    char wrong[255];
    cout << "type your word (press {-} to retype the word): ";
    for(long long i=0; i<letters; i++){
        word[i] = _getch();
        if(word[i] == '-'){
            i=-1;
            ZeroMemory(word, letters + 1);
            cout << "\nretype it: ";
        }
        answ[i] = '-';
        wrong[i] = ' ';
    }
    int j = 0;
    system("CLS");
    PlaySound("POL-doctor-gadget-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    START:
    system("CLS");
    cout << "The Word: ";
    for(long long i=0; i<letters; i++){
    cout << answ[i];}
    cout << "\n\nWrong Letters: ";
    for(long long i=0; i<letters; i++){
    cout << wrong[i] << " ";}
    cout << "\n\nRemaining Tries: ";
    for(long long i=0; i< j * -1 + 10; i++){
        cout << "+";
    }
    guess[j] = _getch();
    for(long long i=0; i<letters; i++){
        if(guess[j] == word[i]){
            answ[i] = guess[j];
            LoL = true;
        }
        if(guess[j] == wrong[i]){
            LoL = true;
        }
    }
    lOl = false;
    for(long long i=0; i<letters; i++){
        if(guess[j] == answ[i] && guess[j] != '-' && !LoL){
            lOl = true;
        }
    }
    if(!lOl){wrong[j] = guess[j];}
    if(LoL){
        LoL = false;
        goto TestFirst;
    }
    j++;
    TestFirst:
    w = 0;
    for(long long i=0; i<letters; i++){
        if(answ[i]!='-'){w++;}
    }
    if(w >= letters){
        goto WINNER;
    }

    if(j>9){
        cout << "\n\nYou Lost..";
        Sleep(1000);
        cout << "\nThe Word was [";
        for(long long i=0; i<letters; i++){
            cout << word[i];
        }
        cout << "]\nBetter Luck Next Time!!\n\n";
        Sleep(1000);
        return 0;
    }
    goto START;
    WINNER:
    cout << "\n\nYou... ";
    Sleep(750);
    cout << "WON!!!!";
    return 0;
}

int Online_Hangman(bool IsServer, SOCKET sock){
    string EorG;
    char buf[1];
    if(IsServer) //server:
    {
        cout << "play as guesser(g) or as executioner(e)\n";
        reServer:
        cin >> EorG;
        if(EorG != "e" && EorG != "g")
        {
            cout << "invalid input\n";
            goto reServer;
        }
        ///e or g send()
        send(sock, EorG.c_str(), EorG.size(), 0);
    }
    else //client:
    {
        cout << "Waiting for server to choose player roles... \n";
        ///e or g recv()
        recv(sock, buf, 1, 0);
        if(buf[0] == 'e')
        {
            EorG = "g";
            cout << "Server chose to play as executioner\nyou'll play as guesser\n";
        }
        else if(buf[0] == 'g')
        {
            EorG = "e";
            cout << "Server chose to play as guesser\nyou'll play as executioner\n";
        }
        else
        {
            cout << "not E nor G\n";
            cout << "leaving...\n";
            cin.ignore();
            return 0;
        }
    }
    int lettersNUM;
    if(EorG == "e") //e:
    {
        cout << "how many letters?\n--{";
        cin >> lettersNUM;
        ///letters convert to string
        stringstream streat;
        streat << lettersNUM;
        string lettersNUMstr = streat.str();
        ///letters send()
        send(sock, lettersNUMstr.c_str(), lettersNUMstr.size(), 0);
    }
    else if(EorG == "g") //g:
    {
        char lettersNUMbuf[4096];
        ///letters recv()
        recv(sock, lettersNUMbuf, 4096, 0);
        ///letters convert to int
        string lettersNUMstr(lettersNUMbuf, 4096);
        stringstream steer(lettersNUMstr);
        steer >> lettersNUM;
        cout << "the word has " << lettersNUM << " letters!";
    }
    else
    {
        cout << "not E nor G\n";
        cout << "leaving...\n";
        cin.ignore();
        return 0;
    }
    //word[num of letters]
    char word[lettersNUM];
    char answ[lettersNUM];
    char wrong[255];
    char guess[255];
    bool LoL;
    bool lOl;
    if(EorG == "e") //e:
    {
        cout << "Type the word here: ";
        for(long long i=0; i<lettersNUM; i++){
            word[i] = _getch();
            if(word[i] == '-'){
                i=-1;
                ZeroMemory(word, lettersNUM + 1);
                cout << "\nretype it: ";
            }
        }
        ///word send()
        send(sock, word , lettersNUM + 1 , 0);
        system("CLS");
    }
    else if(EorG == "g") //g:
    {
        ///word recv()
        recv(sock, word , lettersNUM + 1 , 0);
    }
    for(long long i=0; i<lettersNUM; i++){
        answ[i] = '-';
        wrong[i] = ' ';
    }

    int j = 0;
    PlaySound("POL-doctor-gadget-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    START:
    system("CLS");

    if(EorG == "e")
    {
        cout << "    spectating the guesser: \n\n";
    }
    cout << "The Word: ";
    for(long long i=0; i<lettersNUM; i++){
    cout << answ[i];}
    cout << "\n\nWrong Letters: ";
    for(long long i=0; i<lettersNUM; i++){
    cout << wrong[i] << " ";}
    cout << "\n\nRemaining Tries: ";
    for(long long i=0; i< j * -1 + 10; i++)
    {
        cout << "+";
    }
    char gus[1];
    if(EorG == "e")
    {
        recv(sock, gus, 1, 0);
        guess[j] = gus[0];
    }
    else if(EorG == "g")
    {
        guess[j] = _getch();
        gus[0] = guess[j];
        send(sock, gus , 1, 0);
    }

    for(long long i=0; i<lettersNUM; i++){
        if(guess[j] == word[i]){
            answ[i] = guess[j];
            LoL = true;
        }
        if(guess[j] == wrong[i]){
            LoL = true;
        }
    }
    lOl = false;
    for(long long i=0; i<lettersNUM; i++){
        if(guess[j] == answ[i] && guess[j] != '-' && !LoL){
            lOl = true;
        }
    }
    if(!lOl){wrong[j] = guess[j];}
    if(LoL){
        LoL = false;
        goto TestFirst;
    }
    j++;
    TestFirst:
    int w = 0;
    for(long long i=0; i<lettersNUM; i++){
        if(answ[i]!='-'){w++;}
    }
    if(w >= lettersNUM){
        goto WINNER;
    }
    if(j>9){
        if(EorG == "e")
        {
            cout << "\n\nYou Won!!";
            cout << "\nthe word was [ " << word << " ]!\n";
        }
        else if(EorG == "g")
        {
            cout << "\n\nYou lost...";
            cout << "\nthe word was [ " << word << " ]!\n";
        }
        return 0;
    }
    goto START;
    WINNER:
    if(EorG == "e")
    {
        cout << "\n\nYou lost...";
        cout << "\nthe word was [ " << word << " ]!\n";
    }
    else if(EorG == "g")
    {
        cout << "\n\nYou Won!!";
        cout << "\nthe word was [ " << word << " ]!\n";
    }
    return 0;
}

int XandOIfAnswerIsXorO(char answer)
{
    if(answer == 'X'){
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),12);
        cout << answer;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
        return 0;
    }
    else if(answer == 'O'){
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),10);
        cout << answer;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
        return 1;
    }
    else
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
        cout << answer;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
        return 2;
    }
    return -1;
}

int XandOScreen(bool Xturn, char answer[9])
{
    cout << "| ";
    XandOIfAnswerIsXorO(answer[0]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[1]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[2]);
    cout << " |";
    cout << endl << endl;
    cout << "| ";
    XandOIfAnswerIsXorO(answer[3]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[4]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[5]);
    cout << " |";
    cout << endl << endl;
    cout << "| ";
    XandOIfAnswerIsXorO(answer[6]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[7]);
    cout << " | ";
    XandOIfAnswerIsXorO(answer[8]);
    cout << " |";
    cout << endl << endl;
    cout << "turn = ";
    if(Xturn){SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),12);
    cout << "X";}else{SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),10);
    cout << "O";}
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
    cout << endl;
    return 0;
}

bool XandOAnyWinner(char answer[9])
{
    if(    (answer[0] == answer[1] && answer[0] == answer[2])
        || (answer[3] == answer[4] && answer[3] == answer[5])
        || (answer[6] == answer[7] && answer[6] == answer[8])
        || (answer[0] == answer[3] && answer[0] == answer[6])
        || (answer[1] == answer[4] && answer[1] == answer[7])
        || (answer[2] == answer[5] && answer[2] == answer[8])
        || (answer[0] == answer[4] && answer[0] == answer[8])
        || (answer[2] == answer[4] && answer[2] == answer[6]) )
    {
        return true;
    }
    return false;
}

int XandO()
{
    RESTART:
    bool IsXTurn = true;
    char answer[9], Num;
    answer[0] = '1';answer[1] = '2';answer[2] = '3';
    answer[3] = '4';answer[4] = '5';answer[5] = '6';
    answer[6] = '7';answer[7] = '8';answer[8] = '9';
    long long AllChoosen = 0;
    START:
    system("CLS");
    PlaySound("POL-ninja-panda-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    XandOScreen(IsXTurn, answer);
    if(true)
    {
        Num = _getch();
        switch(Num)
        {
        case '1':
            if(answer[0] == 'X' || answer[0] == 'O'){goto START;}
            else if(IsXTurn){answer[0] = 'X';}else{answer[0] = 'O';}
            break;
        case '2':
            if(answer[1] == 'X' || answer[1] == 'O'){goto START;}
            else if(IsXTurn){answer[1] = 'X';}else{answer[1] = 'O';}
            break;
        case '3':
            if(answer[2] == 'X' || answer[2] == 'O'){goto START;}
            else if(IsXTurn){answer[2] = 'X';}else{answer[2] = 'O';}
            break;
        case '4':
            if(answer[3] == 'X' || answer[3] == 'O'){goto START;}
            else if(IsXTurn){answer[3] = 'X';}else{answer[3] = 'O';}
            break;
        case '5':
            if(answer[4] == 'X' || answer[4] == 'O'){goto START;}
            else if(IsXTurn){answer[4] = 'X';}else{answer[4] = 'O';}
            break;
        case '6':
            if(answer[5] == 'X' || answer[5] == 'O'){goto START;}
            else if(IsXTurn){answer[5] = 'X';}else{answer[5] = 'O';}
            break;
        case '7':
            if(answer[6] == 'X' || answer[6] == 'O'){goto START;}
            else if(IsXTurn){answer[6] = 'X';}else{answer[6] = 'O';}
            break;
        case '8':
            if(answer[7] == 'X' || answer[7] == 'O'){goto START;}
            else if(IsXTurn){answer[7] = 'X';}else{answer[7] = 'O';}
            break;
        case '9':
            if(answer[8] == 'X' || answer[8] == 'O'){goto START;}
            else if(IsXTurn){answer[8] = 'X';}else{answer[8] = 'O';}
            break;
        default:
            goto START;
        }
        if(XandOAnyWinner(answer))
        {
            goto WINNER;
        }
        IsXTurn = !IsXTurn;
        AllChoosen++;
    }
    if (AllChoosen >= 9){
        goto DRAW;
    }
    goto START;
    WINNER:
    system("CLS");
    cout << "And The Winner is... ";
    Sleep(3000);
    if(IsXTurn){cout << "X!\n";}else{cout << "O!\n";}
    XandOScreen(IsXTurn, answer);
    return 0;


    DRAW:
    system("CLS");
    cout << "well, it's a draw...\n" <<endl;
    Sleep(3000);
    XandOScreen(IsXTurn, answer);
    Sleep(5000);
    goto RESTART;
}

int Online_XandO(bool IsServer, SOCKET sock)
{
    RESTART:  //restart;
    char choice[1];
    char answer[9], Num[1];
    answer[0] = '1';answer[1] = '2';answer[2] = '3';
    answer[3] = '4';answer[4] = '5';answer[5] = '6';
    answer[6] = '7';answer[7] = '8';answer[8] = '9';
    long long AllChoosen = 0;
    bool IsXTurn, MyTurnX;
    if (IsServer) //server:
    {
        cout << "Would you like to play as X(x) or as O(o)?\n";
        reCHOOSE:
        cin >> choice[0];
        if(choice[0] == 'x')
        {
            IsXTurn = true;
            MyTurnX = true;
        }
        else if(choice[0] == 'o')
        {
            IsXTurn = false;
            MyTurnX = false;
        }
        else
        {
            cout << "Invalid character.\n";
            goto reCHOOSE;
        }
        //send X or O
        send(sock, choice, 1, 0);
    }
    else if (!IsServer) //client:
    {
        cout << "Waiting for server to choose player roles...\n";
        //recv X or O
        recv(sock, choice, 1, 0);
        if(choice[0] == 'x')
        {
            IsXTurn = true;
            MyTurnX = false;
            choice[0] = 'o';
        }
        else if(choice[0] == 'o')
        {
            IsXTurn = false;
            MyTurnX = true;
            choice[0] = 'x';
        }
        else
        {
            cout << "Error, not X nor O\n";
            cout << "Leaving...";
            cin.ignore();
            return 0;
        }
    }
    START:
    system("CLS");
    PlaySound("POL-ninja-panda-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    XandOScreen(IsXTurn, answer);
    cout << "You are on the " << choice[0] << " Team\n";

    if(MyTurnX)//X play (send and recv)
    {
        Num[0] = _getch();
        switch(Num[0])
        {
        case '1':
            if(answer[0] == 'X' || answer[0] == 'O'){goto START;}
            else if(IsXTurn){answer[0] = 'X';}else{answer[0] = 'O';}
            break;
        case '2':
            if(answer[1] == 'X' || answer[1] == 'O'){goto START;}
            else if(IsXTurn){answer[1] = 'X';}else{answer[1] = 'O';}
            break;
        case '3':
            if(answer[2] == 'X' || answer[2] == 'O'){goto START;}
            else if(IsXTurn){answer[2] = 'X';}else{answer[2] = 'O';}
            break;
        case '4':
            if(answer[3] == 'X' || answer[3] == 'O'){goto START;}
            else if(IsXTurn){answer[3] = 'X';}else{answer[3] = 'O';}
            break;
        case '5':
            if(answer[4] == 'X' || answer[4] == 'O'){goto START;}
            else if(IsXTurn){answer[4] = 'X';}else{answer[4] = 'O';}
            break;
        case '6':
            if(answer[5] == 'X' || answer[5] == 'O'){goto START;}
            else if(IsXTurn){answer[5] = 'X';}else{answer[5] = 'O';}
            break;
        case '7':
            if(answer[6] == 'X' || answer[6] == 'O'){goto START;}
            else if(IsXTurn){answer[6] = 'X';}else{answer[6] = 'O';}
            break;
        case '8':
            if(answer[7] == 'X' || answer[7] == 'O'){goto START;}
            else if(IsXTurn){answer[7] = 'X';}else{answer[7] = 'O';}
            break;
        case '9':
            if(answer[8] == 'X' || answer[8] == 'O'){goto START;}
            else if(IsXTurn){answer[8] = 'X';}else{answer[8] = 'O';}
            break;
        default:
            goto START;
        }
        send(sock, Num, 1, 0);
        if(XandOAnyWinner(answer))
        {
            goto WINNER;
        }
    }
    else if(!MyTurnX)//O play (send and recv)
    {
        recv(sock, Num, 1, 0);
        switch(Num[0])
        {
        case '1':
            if(answer[0] == 'X' || answer[0] == 'O'){goto START;}
            else if(IsXTurn){answer[0] = 'X';}else{answer[0] = 'O';}
            break;
        case '2':
            if(answer[1] == 'X' || answer[1] == 'O'){goto START;}
            else if(IsXTurn){answer[1] = 'X';}else{answer[1] = 'O';}
            break;
        case '3':
            if(answer[2] == 'X' || answer[2] == 'O'){goto START;}
            else if(IsXTurn){answer[2] = 'X';}else{answer[2] = 'O';}
            break;
        case '4':
            if(answer[3] == 'X' || answer[3] == 'O'){goto START;}
            else if(IsXTurn){answer[3] = 'X';}else{answer[3] = 'O';}
            break;
        case '5':
            if(answer[4] == 'X' || answer[4] == 'O'){goto START;}
            else if(IsXTurn){answer[4] = 'X';}else{answer[4] = 'O';}
            break;
        case '6':
            if(answer[5] == 'X' || answer[5] == 'O'){goto START;}
            else if(IsXTurn){answer[5] = 'X';}else{answer[5] = 'O';}
            break;
        case '7':
            if(answer[6] == 'X' || answer[6] == 'O'){goto START;}
            else if(IsXTurn){answer[6] = 'X';}else{answer[6] = 'O';}
            break;
        case '8':
            if(answer[7] == 'X' || answer[7] == 'O'){goto START;}
            else if(IsXTurn){answer[7] = 'X';}else{answer[7] = 'O';}
            break;
        case '9':
            if(answer[8] == 'X' || answer[8] == 'O'){goto START;}
            else if(IsXTurn){answer[8] = 'X';}else{answer[8] = 'O';}
            break;
        default:
            goto START;
        }
        if(XandOAnyWinner(answer))
        {
            goto WINNER;
        }
    }
    AllChoosen++;
    if (AllChoosen >= 9){
        goto DRAW;
    }
    IsXTurn = !IsXTurn;
    MyTurnX = !MyTurnX;
    /*
        if(winner or draw)
            break
    */
    goto START;
    return 0;

    //winner:
    WINNER:
    system("CLS");
    cout << "And The Winner is... ";
    Sleep(3000);
    if(IsXTurn){cout << "X!\n";}else{cout << "O!\n";}
    XandOScreen(IsXTurn, answer);
    cout << "You are on the " << choice[0] << " Team\n\n";
    return 0;

    //draw:
    DRAW:
    system("CLS");
    cout << "well, it's a draw...\n" <<endl;
    Sleep(3000);
    XandOScreen(IsXTurn, answer);
    cout << "You are on the " << choice[0] << " Team\n\n";
    //restart
    Sleep(5000);
    goto RESTART;
}

int MathType(long long type){
    char types;
    switch(type){
    case 0:
        types = '+';
        break;
    case 1:
        types = '-';
        break;
    case 2:
        types = '*';
        break;
    case 3:
        types = '/';
        break;
    default:
        cout << "\nERROR\n";
        Sleep(2000);
        break;
    }
    return types;
}

int MathRealAnsw(double a, double b, long long type){
    long long realAnsw;
    switch(type){
    case 0:
        realAnsw = a + b;
        break;
    case 1:
        realAnsw = a - b;
        break;
    case 2:
        realAnsw = a * b;
        break;
    case 3:
        realAnsw = a / b;
        break;

    default:
        cout << "\nERROR\n";
        Sleep(2000);
        break;
    }
    return realAnsw;
}

int Math(){
    double a,b,a1,b1,a2,b2;
    long long type,type1,type2, answ, realAnsw, realAnsw1, realAnsw2;
    char types,types1,types2;
    bool In=true,In1=true,In2=true;
    double score = 0;
    system("CLS");
    PlaySound("POL-mad-run-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    START:
    a = rand() % 13;
    a1= rand() % 13;
    a2= rand() % 13;
    b = rand() % 13;
    b1= rand() % 13;
    b2= rand() % 13;
    type = rand() % 4;
    type1= rand() % 4;
    type2= rand() % 4;
    ///add winner
    if(In && !In1 && !In2){
        cout << "\nPlayer One Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In1 && !In && !In2){
        cout << "\nPlayer Two Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In2 && !In && !In1){
        cout << "\nPlayer Three Has Successfully Won The Game!!";
        return 0;
    }
    realAnsw = MathRealAnsw(a ,b ,type );
    types = MathType(type );
    realAnsw1= MathRealAnsw(a1,b1,type1);
    types1= MathType(type1);
    realAnsw2= MathRealAnsw(a2,b2,type2);
    types2= MathType(type2);
    if(In){
        cout << "Round: ";
        cout << score;
        cout << "\n(player one)\nCalculate This Problem: " << a << " " << types << " " << b << " = ";
        cin >> answ;
        cout << "\n";
        system("CLS");
        if (answ != realAnsw){goto LOSER;}
    }
    ///add winner
    if(In && !In1 && !In2){
        cout << "\nPlayer One Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In1 && !In && !In2){
        cout << "\nPlayer Two Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In2 && !In && !In1){
        cout << "\nPlayer Three Has Successfully Won The Game!!";
        return 0;
    }
    system("CLS");
    if(In1){
        cout << "Round: ";
        cout << score;
        cout << "\n(player two)\nCalculate This Problem: " << a1<< " " << types1<< " " << b1<< " = ";
        cin >> answ;
        cout << "\n";
        system("CLS");
        if (answ != realAnsw1){goto LOSER1;}
    }
    ///add winner
    if(In && !In1 && !In2){
        cout << "\nPlayer One Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In1 && !In && !In2){
        cout << "\nPlayer Two Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In2 && !In && !In1){
        cout << "\nPlayer Three Has Successfully Won The Game!!";
        return 0;
    }
    system("CLS");
    if(In2){
        cout << "Round: ";
        cout << score;
        cout << "\n(player three)\nCalculate This Problem: " << a2<< " " << types2<< " " << b2<< " = ";
        cin >> answ;
        cout << "\n";
        system("CLS");
        if (answ != realAnsw2){goto LOSER2;}
    }
    ///add winner
    if(In && !In1 && !In2){
        cout << "\nPlayer One Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In1 && !In && !In2){
        cout << "\nPlayer Two Has Successfully Won The Game!!";
        return 0;
    }
    ///add winner
    if(In2 && !In && !In1){
        cout << "\nPlayer Three Has Successfully Won The Game!!";
        return 0;
    }
    score++;
    system("CLS");
    goto START;
    LOSER:
    In = false;
    cout << "Player One Lost!\n\n";
    goto START;
    LOSER1:
    In1= false;
    cout << "Player Two Lost!\n\n";
    goto START;
    LOSER2:
    In2= false;
    cout << "Player Three Lost!\n\n";
    goto START;
}

int Simon()
{
    char block[4];
    int blinks[255];
    int answer[255];
    char answerch;
    block[0] = '1';
    block[1] = '2';
    block[2] = '3';
    block[3] = '4';
    system("CLS");
    cout << "| " << block[0] << " | " << block[1] << " | " << block[2] << " | " << block[3] << " |\n";
    Sleep(1000);
    int j = 0;
    PlaySound("POL-hitch-a-ride-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    START:
    blinks[j] = rand() % 4;
    for(long long i = 0; i < j; i++)
    {
        block[ blinks[i] ] = 'X';
        system("CLS");
        cout << "remember: \n";
        cout << "| " << block[0] << " | " << block[1] << " | " << block[2] << " | " << block[3] << " |\n";
        Sleep(j * -1 + 765);
        block[0] = '1';
        block[1] = '2';
        block[2] = '3';
        block[3] = '4';
        system("CLS");
        cout << "remember: \n";
        cout << "| " << block[0] << " | " << block[1] << " | " << block[2] << " | " << block[3] << " |\n";
        Sleep(j * -1 + 765);
    }
    system("CLS");
    cout << "repeat: \n";
    cout << "| " << block[0] << " | " << block[1] << " | " << block[2] << " | " << block[3] << " |\n";
    for(long long i = 0; i < j; i++)
    {
        answerch = _getch();
        switch(answerch)
        {
        case '1':
            answer[i] = 1;
            break;
        case '2':
            answer[i] = 2;
            break;
        case '3':
            answer[i] = 3;
            break;
        case '4':
            answer[i] = 4;
            break;
        }
        if(answer[i] != blinks[i]+1)
        {
            goto LOSER;
        }
    }
    j++;
    goto START;
    LOSER:
    system("CLS");
    cout << "You Lost...\n";
    return 0;
}

int beta(){
    cout << "|-----------------------------------------------------------------------------|" << endl;
    cout << "|                              -{[=Change log=]}-                             |" << endl;
    cout << "|                                   [v0.3]                                    |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "| + Added Better Menus.                                                       |" << endl;
    cout << "| ! Fixed a bug in Online TicTacToe.                                          |" << endl;
    cout << "| + Added more Music (for Credits, press c on main menu).                     |" << endl;
    cout << "| + Added a new game! In Simon, you have to remember the pattern and repeat   |" << endl;
    cout << "|       it in you're turn. The game gets harder as you progress.              |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|-----------------------------------------------------------------------------|" << endl;
    char escapethefunction;
    escapethefunction = _getch();
    cout << escapethefunction;
    return 0;
}

int Online(){
    reset:
    PlaySound(" ", NULL, SND_FILENAME|SND_ASYNC); // remove sounds
    cout << "press s for server and c for client.\nleave with (n)\n";
    char console;
    console = _getch();
    switch(console)
    {
    case 's':
        Server();
        break;
    case 'c':
        client();
        break;
    case 'n':
        return 0;
    default:
        cout << "\nincorrect arguments\n";
        goto reset;
        break;
    }
    return 0;
}

int Online_Hub(bool IsServer, SOCKET sock)
{
    char choice[1];
    system("CLS");
    START:
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
    PlaySound("POL-brave-worm-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); /// set online sound
    cout << "|-----------------------------------------------------------------------------|" << endl;
    cout << "|                              -{[=Game   Hub=]}-                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   1> Rock Paper Scissors                         2> Hangman                 |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   3> Tic Tac Toe                                 X> Math Problems           |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   5> Chat Room                                                              |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|      -{ Online mode }-          c> Credits           t> Exit Online Mode    |" << endl;
    cout << "|      X> Latest features           [v0.3]                                    |" << endl;
    cout << "|-----------------------------------------------------------------------------|" << endl;
    if(IsServer)
    {
        cin >> choice[0];
        send(sock, choice, 1, 0);
    }
    else if(!IsServer)
    {
        cout << "Waiting for server to choose a game...";
        int bytesRecieved = recv(sock, choice, 1, 0);
        if(bytesRecieved == SOCKET_ERROR)
        {
            cout << "error in recv()\n";
            cin.ignore();
            return 0;
        }
        if(bytesRecieved == 0){
            cout << "client disconnected\n";
            cin.ignore();
            return 0;
        }
    }
    system("CLS");
    switch(choice[0]){
    case '1':
        Online_RockPaperScissors(IsServer, sock);
        Sleep(4000);
        break;
    case '2':
        Online_Hangman(IsServer, sock);
        Sleep(4000);
        break;
    case '3':
        Online_XandO(IsServer, sock);
        Sleep(4000);
        break;
    case '4':
        cout << "Not Available...";
        Sleep(4000);
        break;
    case '5':
        chat(IsServer, sock);
        Sleep(4000);
        break;
    case 't':
        system("CLS");
        return 0;
        break;
    default:
        cout << "invalid game\n" << endl;
        goto START;
    }
    system("CLS");
    goto START;
    return 0;
}

int Credits()
{
    cout << "|-----------------------------------------------------------------------------|" << endl;
    cout << "|                                -{[=Credits=]}-                              |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|  Sound Effects from PlayOnLoop.com    Background music from PlayOnLoop.com  |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|  v0.3 by clickednebula3                                                     |" << endl;
    cout << "|   Please report any bugs or issues to clickednebula3#4710 on discord        |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|  Licensed under Creative Commons by Attribution 4.0                         |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|-----------------------------------------------------------------------------|" << endl;
    char escapethefunction;
    escapethefunction = _getch();
    cout << escapethefunction;
    return 0;
}

int main()///better menu
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
    char choice;
    Sleep(500);
    PlaySound("POL-digital-impact-02.wav", NULL, SND_FILENAME|SND_ASYNC); // Sound Effects
    cout << "\n     A game by ";
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),9);
    cout << "clickednebula3";
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
    Sleep(2000);
    cout << "\n                     Simpler Game";
    Sleep(2000);
    system("CLS");
    START:
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),15);
    PlaySound("POL-magical-sun-short.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // music
    cout << "|-----------------------------------------------------------------------------|" << endl;
    cout << "|                              -{[=Game   Hub=]}-                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   1> Rock Paper Scissors                         2> Hangman                 |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   3> Tic Tac Toe                                 4> Math problems           |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|   X> Chat                                        6> Simon                   |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|                                                                             |" << endl;
    cout << "|      n> Online mode             c> Credits           t> Exit Game Hub       |" << endl;
    cout << "|      f> Latest features           [v0.3]                                    |" << endl;
    cout << "|-----------------------------------------------------------------------------|" << endl;
    choice = _getch();
    system("CLS");
    switch(choice){
    case '1':
        RockPaperScissors();
        Sleep(4000);
        break;
    case '2':
        Hangman();
        Sleep(4000);
        break;
    case '3':
        XandO();
        Sleep(4000);
        break;
    case '4':
        Math();
        Sleep(4000);
        break;
    case '6':
        Simon();
        Sleep(4000);
        break;
    case 'n':
        Online();
        break;
    case 'c':
        Credits();
        break;
    case 'f':
        beta();
        break;
    case 't':
        goto END;
        break;
    default:
        cout << "invalid game\n" << endl;
        goto START;
    }
    system("CLS");
    goto START;
    END:
    system("CLS");
    cout << "\n    Bye! come again later!\n";
    PlaySound("POL-digital-impact-02.wav", NULL, SND_FILENAME|SND_LOOP|SND_ASYNC); // Sound Effects
    Sleep(3000);
    return 0;
}
