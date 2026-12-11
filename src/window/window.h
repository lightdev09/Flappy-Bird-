#pragma once 
#include "SDL_video.h"
#include <array>
#include <string>
#include "SDL.h"
class Window
{
    int width;
    int height;
    std::string name;
    SDL_Window* window = nullptr;
    SDL_Event event{};
    std::array<bool, SDL_NUM_SCANCODES> pressedKeys{};
    Uint64 lastCounter = 0;
    Uint64 counterFrequency = 0;
    bool deltaTimerStarted = false;
    public:
        bool windowShouldClose = false;
        bool isResized = false;
        bool isMinimized;
        Window(int w, int h, const std::string& _name);
        void pollEvents();
        float getDeltaTime();
        bool isKeyPressed(SDL_Keycode key) const;
        int getWidth(){return width ;};
        int getHeight() {return height;}
        void swapWindow();

};
