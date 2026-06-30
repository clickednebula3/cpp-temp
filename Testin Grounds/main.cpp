#include <iostream>
#include <stdlib.h>
#include <unistd.h>
#include <conio.h>
#include <stdio.h>
#include <cstdlib>
#include <windows.h>
#include <string>
#include <iomanip>
#include <complex>
#include <winuser.h>
#include <cmath>
using namespace std;
void toClipboard(HWND hwnd, const std::string &s){
	OpenClipboard(hwnd);
	EmptyClipboard();
	HGLOBAL hg=GlobalAlloc(GMEM_MOVEABLE,s.size()+1);
	if (!hg){
		CloseClipboard();
		return;
	}
	memcpy(GlobalLock(hg),s.c_str(),s.size()+1);
	GlobalUnlock(hg);
	SetClipboardData(CF_TEXT,hg);
	CloseClipboard();
	GlobalFree(hg);
}
int main(){
    cout << "This will auto generate and copy random text.";
    cout << "\nyou don't even have to keep the window active!";
    cout << "\nperfect for spamming";
    cout << "\nText:";
    cout << "\n----------------------------";
    cout << "\n";
    Sleep(7000);
    START:
    char More;
    if(More == '!'){
        return 0;
    }
    //MessageBox( NULL, text, "omg", MB_OK );
    char lol;
    string text;
    for(long long i=0; i<10; i++){
        for(long long j=0; j<199; j++){
            lol = rand() % 50 + 50;
            //cout << lol;
            text += lol;
        }
        text+="\n";
        //cout << "\n";
    }
    //cout << "----------------\n";
    cout << text;
	size_t len = strlen(text.c_str());
	cout << "----------------------------{" << len << "} chars copied." << endl;
	HWND hwnd = GetDesktopWindow();
	toClipboard(hwnd, text);
	cin.clear();
	//cin.ignore(255, '\n');
	//cin.get();
	//More = _getch();
	Sleep(750);
	goto START;
}
