#pragma comment(lib, "Version.lib")
#include <chrono>
#include <windows.h>
#include <vector>

class BaseUtilites {
public:
    static float GetGenshinGameFPS();
    static char* GetGenshinGameVersion();
    static char* GetSystemProccessor();
    static char* GetSystemVideoCard();
    static char* GetSystemRAM();

private:
    static std::chrono::steady_clock::time_point lastFrame;
    static float fps;
};
