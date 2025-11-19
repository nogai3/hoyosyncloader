#include "OverlayApp.h"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) 
{
	OverlayApp app;
	if (!app.Init())
		return -1;

	app.Run();
	app.Shutdown();
	return 0;
}