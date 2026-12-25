#include <winsock2.h>
#include <windows.h>
#include <gdiplus.h>
#include <sockpp/tcp_connector.h>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

HBITMAP captureScreen() {
    HDC screen = GetDC(nullptr);
    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);

    HDC mem_obj = CreateCompatibleDC(screen);
    HBITMAP image = CreateCompatibleBitmap(screen, width, height);

    HGDIOBJ old_obj = SelectObject(mem_obj, image);
    BitBlt(mem_obj, 0, 0, width, height, screen, 0, 0, SRCCOPY);
    SelectObject(mem_obj, old_obj);
    DeleteDC(mem_obj);
    ReleaseDC(nullptr, screen);
    return image;
}

bool savetoJpeg(HBITMAP image) {
    CLSID jpegencoder;
    CLSIDFromString(L"{557CF401-1A04-11D3-9A73-0000F81EF32E}", &jpegencoder);

    Gdiplus::Status status;

    Gdiplus::Bitmap bitmap(image, nullptr);
    status = bitmap.Save(L"screenshot.jpg", &jpegencoder, nullptr);

    return status == Gdiplus::Ok;
}

int main() {
    SetProcessDPIAware();
    sockpp::initialize();
    sockpp::tcp_connector server;
    while(!server.connect(sockpp::inet_address("127.0.0.1", 5555))){
        Sleep(500);
    }
    std::cout << "connected to server" << std::endl;
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
    while (true) {
        HBITMAP screenshot = captureScreen();
        if (!savetoJpeg(screenshot)) {
            std::cerr << "failed to save image to jpeg" << std::endl;
            DeleteObject(screenshot);
            return 1;
        }
        std::ifstream file("screenshot.jpg", std::ios::binary);
        file.seekg(0, std::ios::end);
        std::uint32_t size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<char> jpeg(size);
        file.read(jpeg.data(), size);
        if (server.write_n(&size, sizeof(size)) != sizeof(size) || server.write_n(jpeg.data(), size) != size){
            DeleteObject(screenshot);
            break;
        }
        DeleteObject(screenshot);
    }
    Gdiplus::GdiplusShutdown(token);
    return 0;
}
