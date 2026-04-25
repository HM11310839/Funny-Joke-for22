#include<bits/stdc++.h>
#include<windows.h>
#include <ctime>
using namespace std;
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
	string s1 = "HiteVision4";
	s1 = s1 + char('a' + rand()%26);
	string s2 = "title " + s1; 
	system(s2.c_str());
		HWND self = FindWindowA(NULL,s1.c_str());
	while (self == NULL){
		self = FindWindowA(NULL,s1.c_str());
	}
	LONG_PTR style = GetWindowLongPtr(self, GWL_EXSTYLE);
	SetWindowLongPtr(self, GWL_EXSTYLE, style | WS_EX_LAYERED);
	SetLayeredWindowAttributes(self, 0, 0, LWA_ALPHA);
	SetWindowPos(self,HWND_BOTTOM,0,0,0,0,SWP_SHOWWINDOW);
	
	MessageBeep(MB_ICONERROR);
	system("start D:\\ºèºÏ\\resources\\a.exe");
	MessageBeep(MB_ICONERROR);
	system("shutdown /r /o /c \"ÏµÍ³ÐÞ¸´\" /d p:2:18 /t 3");
	
    return 0;
}
