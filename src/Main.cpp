#include "PPMLoader.h"
#include "Renderer.h"
#include "Window.h"
#include <iostream>
#include <thread>
int programMain(int argc, char *argv[]) {
    if (argc != 2) {
        std::cout << "Usage: ppmloader.exe x.ppm\n";
        return 0;
    }
    std::string filename = argv[1];
    size2       buffersize;
    u32        *imageBuffer = nullptr;

    std::thread ppmThread(loadPPM, filename, &imageBuffer, &buffersize);

    std::string windowName = "PPMLoader - " + filename;
    Window      window(windowName.c_str(), 0, 0, "res\\icon.ico");
    window.removeConsole();
    Renderer renderer(&window);
    ppmThread.join();
    if (imageBuffer == nullptr) {
        MessageBoxA(window.get(), "Invalid ppm file", "ERROR", MB_OK);
        return 1;
    }
    window.resize(buffersize.x, buffersize.y);
    window.hideWindow(false);
    while (window.isOpen()) {
        renderer.clear(0x000000);
        renderer.drawBuffer(imageBuffer, buffersize);
        window.swapBuffers();
        window.processMessages();
        std::this_thread::sleep_for(std::chrono::milliseconds(9));
    }

    free(imageBuffer);
    return 0;
}
int main(int argc, char *argv[]) {
    return programMain(argc, argv);
}
int WINAPI WinMain(
    HINSTANCE,
    HINSTANCE,
    LPSTR,
    int) {
    return programMain(__argc, __argv);
}