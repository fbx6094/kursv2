#include <SDL.h>
#include <SDL_image.h>
#include <sockpp/tcp_acceptor.h>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    sockpp::initialize();
    sockpp::tcp_acceptor server(5555);
    std::cout << "waiting for client " << std::endl;
    sockpp::tcp_socket client = server.accept();
    std::cout << "client connected" << std::endl;

    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG);
    SDL_Window* window = SDL_CreateWindow(
        "server", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 600, 600,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Texture* image = nullptr;
    SDL_Event event;
    bool running = true;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
        std::uint32_t size;
        if (client.read_n(&size, sizeof(size)) != sizeof(size)) break;
        std::vector<char> jpeg(size);
        if (client.read_n(jpeg.data(), size) != size) break;
        std::ofstream file("received.jpg", std::ios::binary);
        file.write(jpeg.data(), jpeg.size());
        file.close();

        if (image) SDL_DestroyTexture(image);
        image = IMG_LoadTexture(renderer, "received.jpg");
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, image, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }
    if (image) SDL_DestroyTexture(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}