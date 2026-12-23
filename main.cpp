#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <SDL3/SDL_timer.h>
#include <cstdio>


#include "game/Game.h"

#define WINDOW_TITLE "Test Window"
#define SCREEN_W 800
#define SCREEN_H 600

//STICKS AND STONES ENGINE
//Early dev

//Currently just creates a window and calls a functioned GameUpdate() every frame.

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

            //OpenGL Functions
            unsigned int triangleVBO;
            glGenBuffers(1, &triangleVBO);


            bool running = true;
            SDL_Event event;


            GameState game{};

            Uint64 startTicks = SDL_GetTicksNS();

            while (running) {
                

                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_QUIT) {
                        running = false;
                    }
                }

                

                Uint64 endTicks = SDL_GetTicksNS();              
                Uint64 deltaTime = (endTicks - startTicks);
                startTicks = endTicks;


                //GameUpdate
                GameUpdate(game, deltaTime);
                //RenderGame
                GameRender(game);

                window.swapWindow();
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

    //Ask for a modern (3.3 core) OpenGL context. Must be set BEFORE creating the window. (learn the hard way)
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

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

    const int version = gladLoadGL(
    reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress)
    );

    if (version == 0){
        std::fprintf(stderr, "Failed to load OpenGL with GLAD\n");
        return false;
    }

    std::printf("OpenGL %d.%d\n",
        GLAD_VERSION_MAJOR(version),
        GLAD_VERSION_MINOR(version));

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