#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <stdexcept>   // 必须：提供 std::runtime_error


// ========== 配置（使用 Unicode 转义，避免源文件编码问题） ==========
const std::wstring IMAGE_FOLDER = 
	L"D:\\Program Files\\WindowsAppData\\Roaming\\hitevision\\";
//    L"D:\\"
//	L"\u9e3f\u5408"
//	L"\\resources\\";


const std::vector<std::wstring> ALLOWED_EXTENSIONS = {
    L"jpg", L"jpeg", L"png", L"webp"
};

// ========== 获取图片文件列表（仅文件名） ==========
std::vector<std::wstring> get_image_files()
{
    std::vector<std::wstring> files;

    for (const auto& ext : ALLOWED_EXTENSIONS)
    {
        std::wstring pattern = IMAGE_FOLDER + L"*." + ext;
        WIN32_FIND_DATAW findData;
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do {
                if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    files.push_back(findData.cFileName);
                }
            } while (FindNextFileW(hFind, &findData));
            FindClose(hFind);
        }
    }

    std::sort(files.begin(), files.end());
    return files;
}

// ========== 设置壁纸 ==========
void set_wallpaper(const std::wstring& image_path)
{
    std::wstring fullPath = IMAGE_FOLDER + image_path;

    WCHAR absPath[MAX_PATH];
    DWORD length = GetFullPathNameW(fullPath.c_str(), MAX_PATH, absPath, NULL);
    if (length == 0 || length >= MAX_PATH)
    {
        throw std::runtime_error("Failed to resolve absolute path.");
    }

    BOOL result = SystemParametersInfoW(
        SPI_SETDESKWALLPAPER,  // 20
        0,
        (PVOID)absPath,
        SPIF_UPDATEINIFILE | SPIF_SENDWININICHANGE  // 0x01 | 0x02
    );

    if (!result)
    {
        std::ostringstream oss;
        oss << "Failed to set wallpaper. Error code: " << GetLastError();
        throw std::runtime_error(oss.str());
    }
}

// ========== 主函数 ==========
int main(int argc, char* argv[])
{
	bool has_start = false;
	bool sdf = false;
	for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--HM39") == 0) {
            has_start = true;
            break;
        }
        if (strcmp(argv[i], "--Reset") == 0){
        	has_start = true;
        	sdf = true;
        	break;
		}
    }

    if (!has_start) {
        return 1;
    }
    
    srand(static_cast<unsigned int>(GetTickCount()));
	system("title wallpaper");
		HWND self = FindWindowA(NULL,"wallpaper");
	while(self == NULL){
		self = FindWindowA(NULL,"wallpaper");
	}
	LONG_PTR style = GetWindowLongPtr(self, GWL_EXSTYLE);
	SetWindowLongPtr(self, GWL_EXSTYLE, style | WS_EX_LAYERED);
	SetLayeredWindowAttributes(self, 0, 0, LWA_ALPHA);
	SetWindowPos(self,HWND_BOTTOM,0,0,0,0,SWP_SHOWWINDOW);
	

    std::vector<std::wstring> video_files = get_image_files();
    std::cout << video_files.size() << " images found." << std::endl;

    if (video_files.empty())
    {
        return 1;
    }

    size_t count = video_files.size();

	if(!sdf){
	    // 随机切换 300 次，间隔 0.5 秒
	    
	    for (int i = 0; i < 640; ++i)
	    {
	        size_t idx = rand() % count;
	        set_wallpaper(video_files[idx]);
	        Sleep(200);
	    }
	}

    // 最后固定为第一张
    set_wallpaper(video_files[0]);

    return 0;
}
