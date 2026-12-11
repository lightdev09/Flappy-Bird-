#include "SDL_keycode.h"
#include "SDL_video.h"
#include "glm/ext/vector_float2.hpp"
#include "random/random.h"
#include "tinygl/color.hpp"
#include "tinygl/renderer.hpp"
#include "tinygl/shapes.hpp"
#include "tinygl/texture.hpp"
#include "tinygl/tinygl.hpp"
#include <exception>
#include <iostream>
#include <vector>
#include "bird/bird.hpp"
#include "window/window.h"
#include "piller/piller.h"
namespace {
constexpr int kWindowWidth = 800;
constexpr int kWindowHeight = 600;
}

bool overlaps(const Bird& bird, const Piller& p) {
    const auto b = bird.getPosition();
    const auto q = p.getPosition();

    return b.x-10 < q.x + p.width &&
           b.x-10 + bird.width > q.x &&
           b.y-10 < q.y + p.height &&
           b.y-10 + bird.height > q.y;
}

int main(int, char**) {
    
    Window window(kWindowWidth,kWindowHeight,"Flappy Bird");
    int exitCode = 0;
    try {
        TinyGl::Renderer renderer(reinterpret_cast<TinyGl::GLLoader>(SDL_GL_GetProcAddress),window.getWidth(),window.getHeight());
        TinyGl::Texture bird("assets/bird.png");
        TinyGl::Texture pillartex("assets/pillar.png");
        TinyGl::Texture backgroundtex("assets/background.png");
        Bird Flappy;
        Flappy.setTexture(bird);
        std::vector<TinyGl::Rectangle> background;
        background.push_back({{0,0},window.getWidth(), window.getHeight(), TinyGl::Color::White});
        background.push_back({{window.getWidth(),0},window.getWidth(), window.getHeight(), TinyGl::Color::White});
        for (auto& bg : background) {
            bg.setTexture(backgroundtex);
        }
        std::vector<Piller> posts;
        int baseHeight = 200;
        int baseX = window.getWidth()-50;
        int baseY = window.getHeight();
        glm::vec2 prevPos{0,0};
        while (!window.windowShouldClose) {
            const float dt = window.getDeltaTime();
            const float parralxSpeed{100*dt};
            if (prevPos == glm::vec2{0,0} || prevPos.x < 400) {
                posts.push_back({baseX,0,baseHeight+Random::between(10, 40), true});
                posts.back().setTexture(pillartex);
                const int bottomY = baseY - Random::between(baseHeight+10, baseHeight+50);
                posts.push_back({baseX, bottomY, baseY - bottomY, false});
                posts.back().setTexture(pillartex);
            }
            if (!posts.empty()) {
                prevPos = posts.back().getPosition();
            }
            if (!background.empty()) {
                for (auto& bg : background) {
                    bg.setPosition({(bg.getPosition().x-parralxSpeed),0});
                }
            }
            if (background[0].getPosition().x + window.getWidth() < 0) {
                        background.erase(background.begin());
                        background.push_back({{window.getWidth(),0},window.getWidth(), window.getHeight(), TinyGl::Color::White});
                        background.back().setTexture(backgroundtex);
                    }
            renderer.clear(TinyGl::Color::Blue);
            renderer.startDrawing();
            for (auto& bg : background) {
                renderer.draw(bg);
            }
            renderer.draw(Flappy);
            for (auto& p : posts) {
                renderer.draw(p);
                p.update(dt);
            }
            if (posts[0].getPosition().x +posts[0].getWidth() <0) {
                posts.erase(posts.begin());
            }
            for (auto& p : posts) {
                if (overlaps(Flappy, p) || Flappy.getPosition().y > window.getHeight()) {
                    return 1;
                }
            }
            renderer.endDrawing();
            window.pollEvents();
            window.swapWindow();
            Flappy.update(dt);
            if (window.isKeyPressed(SDLK_SPACE)) {
                Flappy.velocity = -300;
            }
        }

    } catch (const std::exception& error) {
        std::cerr << "Application error: " << error.what() << '\n';
        exitCode = 1;
    }

    return exitCode;
}
