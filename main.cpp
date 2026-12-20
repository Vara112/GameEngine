#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <cstdio>


#define WINDOW_TITLE "Test Window"
#define SCREEN_W 800
#define SCREEN_H 600

class MainWin{
public:
    MainWin() = default;
    ~MainWin();

    MainWin(const MainWin&) = delete;
    MainWin& operator=(const MainWin&) = delete;

    bool sdl_initalize();
    void swapWindow();

private:
    SDL_Window *windowPtr = NULL;
    SDL_GLContext context = NULL;
};

int main(){

    if (false == SDL_Init(SDL_INIT_VIDEO)){
        std::fprintf(stderr, "SDL_INIT fail: %s\n", SDL_GetError());
        return 1;
    }

    int result = 1;

    {
        MainWin window;

        if (window.sdl_initalize()){
            bool running = true;
            SDL_Event event;

            while (running) {

                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_QUIT) {
                        running = false;
                    }
                }

                glClearColor(0.2f, 0.3f, 0.8f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT);

                window.swapWindow();

                SDL_Delay(1);
            }

            result = 0;
        }
    }

    SDL_Quit();

    if (result == 0){
        std::printf("hello");
    }

    return result;
}


bool MainWin::sdl_initalize(){

    if (context != nullptr){
        return true;
    }

    windowPtr = SDL_CreateWindow(WINDOW_TITLE, SCREEN_W, SCREEN_H, SDL_WINDOW_OPENGL);

    if (windowPtr == nullptr){
        std::fprintf(stderr, "SDL_CreateWindow Fail: %s\n", SDL_GetError());
        return false;
    }

    context = SDL_GL_CreateContext(windowPtr);

    if (context == nullptr){
        std::fprintf(stderr, "OpenGL context failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(windowPtr);
        windowPtr = nullptr;
        return false;
    }

    return true;
}


void MainWin::swapWindow(){

    SDL_GL_SwapWindow(windowPtr);
}


MainWin::~MainWin(){

    if (context != nullptr){
        SDL_GL_DestroyContext(context);
    }

    if (windowPtr != nullptr){
        SDL_DestroyWindow(windowPtr);
    }
}