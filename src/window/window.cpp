#include "window.h"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include <cstddef>
#include <iostream>

Window::Window(int w, int h, const std::string& _name)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
    return ;
}
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    window = SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI);
    if(!window) 
    {
        std::cerr<<"[Window::error]: Unable to create SDL Window\n";
        return;
    }
    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context) {
        std::cerr<<"Failed to create OpenGl Context\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    if (SDL_GL_MakeCurrent(window, context) != 0) {
        std::cerr<< "Failed to activate OpenGL Context: "<< SDL_GetError() << "\n";
        SDL_GL_DeleteContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }
    counterFrequency = SDL_GetPerformanceFrequency();
    int _w,_h;
    SDL_GL_GetDrawableSize(window, &_w, &_h);
    if (_w>0 && _h>0) {
        width = _w;
        height = _h;
    }
}

void Window::swapWindow()
{
    if(window) SDL_GL_SwapWindow(window);
}

float Window::getDeltaTime()
{
    const Uint64 current = SDL_GetPerformanceCounter();
    if (!deltaTimerStarted) {
        lastCounter = current;
        deltaTimerStarted = true;
        return 0.0f;
    }

    const float dt = static_cast<float>(
        static_cast<double>(current - lastCounter) /
        static_cast<double>(counterFrequency));
    lastCounter = current;
    return dt;
}

bool Window::isKeyPressed(SDL_Keycode key) const
{
    const SDL_Scancode scancode = SDL_GetScancodeFromKey(key);
    return scancode != SDL_SCANCODE_UNKNOWN &&
           pressedKeys[static_cast<std::size_t>(scancode)];
}

void Window::pollEvents()
{
    isResized = false;
    pressedKeys.fill(false);
    bool sizeDirty = false;
    const Uint32 windowID = SDL_GetWindowID(window);

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            windowShouldClose = true;
        } else if (event.type == SDL_WINDOWEVENT && event.window.windowID == windowID) {
            switch (event.window.event) {
                case SDL_WINDOWEVENT_SIZE_CHANGED:
                case SDL_WINDOWEVENT_DISPLAY_CHANGED:
                    sizeDirty = true;
                    break;
                case SDL_WINDOWEVENT_MINIMIZED:
                    isMinimized = true;
                    break;
                case SDL_WINDOWEVENT_RESTORED:
                    isMinimized = false;
                    sizeDirty = true;
                    break;
                case SDL_WINDOWEVENT_CLOSE:
                    windowShouldClose = true;
                    break;
                default:
                    break;
            }
        } else if (event.type == SDL_KEYDOWN &&
                   event.key.windowID == windowID &&
                   event.key.repeat == 0) {
            const SDL_Scancode scancode = event.key.keysym.scancode;
            if (scancode != SDL_SCANCODE_UNKNOWN) {
                pressedKeys[static_cast<std::size_t>(scancode)] = true;
            }
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                windowShouldClose = true;
            }
        }
    }

    if (sizeDirty) {
        int newWidth = 0;
        int newHeight = 0;
        SDL_GL_GetDrawableSize(window, &newWidth, &newHeight);

        if (newWidth > 0 && newHeight > 0) {
            isMinimized = false;
            if (newWidth != width || newHeight != height) {
                width = newWidth;
                height = newHeight;
                isResized = true;
            }
        } else {
            isMinimized = true;
        }
    }
}