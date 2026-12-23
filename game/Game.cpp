#include "Game.h"
#include <glad/gl.h>


float trianglePoints[] = {
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.0f,  0.5f, 0.0f
};


void GameUpdate(GameState &game, Uint64 deltaTime){

    game.elapsedTime += deltaTime;
    
    if(game.toggle == 0){
        game.toggle = 1;
    }else{
        game.toggle = 0;
    }

}

void GameRender(const GameState &game){
    


    glClearColor(0.2f, 0.3f, 0.8f, 1.0f);
    

    glClear(GL_COLOR_BUFFER_BIT);

}





bool GameInit(){
    const char* vertexSrc =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main() {\n"
        "    gl_Position = vec4(aPos, 1.0);\n"
        "}\n";
    
    return 0;
}