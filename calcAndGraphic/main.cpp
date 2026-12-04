#include "framework.h"
#include "mainwnd.h"

int APIENTRY wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR, int showCommand) {
    App::MainWindow window(instance);

    if (!window.Create(showCommand))
        return 1;

    return window.Run();
}