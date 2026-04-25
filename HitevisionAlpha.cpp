#include<bits/stdc++.h>
#include<windows.h>
#include <ctime>
using namespace std;

void change_alpha(HWND hwnd,int alpha){
	LONG_PTR style = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
	SetWindowLongPtr(hwnd, GWL_EXSTYLE, style | WS_EX_LAYERED);
	SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
	return;
}
BOOL CALLBACK Enum1(HWND hwnd, LPARAM lParam)
{
    int alpha = rand()%250;
    change_alpha(hwnd,alpha);
	return TRUE;
}

int main(int argc, char* argv[]) {
    bool has_start = false;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--HM39") == 0) {
            has_start = true;
            break;
        }
    }

    if (!has_start) {
        return 1;
    }
    
    srand(static_cast<unsigned>(time(nullptr)));
	string s1 = "HiteVision2";
	s1 = s1 + char('a' + rand()%26);
	string s2 = "title " + s1; 
	system(s2.c_str());
		HWND self = FindWindowA(NULL,s1.c_str());
	while(self == NULL){
		self = FindWindowA(NULL,s1.c_str());
	}
	LONG_PTR style = GetWindowLongPtr(self, GWL_EXSTYLE);
	SetWindowLongPtr(self, GWL_EXSTYLE, style | WS_EX_LAYERED);
	SetLayeredWindowAttributes(self, 0, 0, LWA_ALPHA);
	SetWindowPos(self,HWND_BOTTOM,0,0,0,0,SWP_SHOWWINDOW);
	
	while(true){
		
		EnumWindows(Enum1, NULL);
		Sleep(100);
	}
    return 0;
}
