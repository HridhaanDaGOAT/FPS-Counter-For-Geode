#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>

#include <chrono>
#include <cstdio>
#include <cstdint>

using namespace geode::prelude;

namespace {
struct FpsCounterState {
    CCScene* scene = nullptr;
    CCLabelBMFont* label = nullptr;
    std::chrono::steady_clock::time_point windowStart = std::chrono::steady_clock::now();
    std::uint32_t frameCount = 0;
};

FpsCounterState g_fpsCounter;
}

class $modify(CCDirector) {
    void drawScene() {
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            if (g_fpsCounter.label && this->getRunningScene() == g_fpsCounter.scene) {
                g_fpsCounter.label->removeFromParentAndCleanup(true);
            }
            g_fpsCounter.label = nullptr;
            g_fpsCounter.scene = nullptr;
            g_fpsCounter.frameCount = 0;
            CCDirector::drawScene();
            return;
        }

        auto* scene = this->getRunningScene();
        if (!scene) {
            CCDirector::drawScene();
            return;
        }

        if (scene != g_fpsCounter.scene) {
            g_fpsCounter.scene = scene;
            g_fpsCounter.label = nullptr;
            g_fpsCounter.frameCount = 0;
        }

        if (!g_fpsCounter.label) {
            g_fpsCounter.label = CCLabelBMFont::create("FPS: --", "bigFont.fnt");
            if (g_fpsCounter.label) {
                g_fpsCounter.label->setAnchorPoint({0.f, 1.f});
                g_fpsCounter.label->setScale(0.45f);
                scene->addChild(g_fpsCounter.label, 9999);
            }
            g_fpsCounter.windowStart = std::chrono::steady_clock::now();
        }

        if (g_fpsCounter.label) {
            auto const winSize = this->getWinSize();
            g_fpsCounter.label->setPosition({8.f, winSize.height - 8.f});

            ++g_fpsCounter.frameCount;
            auto const now = std::chrono::steady_clock::now();
            auto const elapsed = std::chrono::duration<double>(now - g_fpsCounter.windowStart).count();
            if (elapsed >= 0.5) {
                char text[32];
                auto const fps = static_cast<double>(g_fpsCounter.frameCount) / elapsed;
                std::snprintf(text, sizeof(text), "FPS: %.0f", fps);
                g_fpsCounter.label->setString(text);
                g_fpsCounter.windowStart = now;
                g_fpsCounter.frameCount = 0;
            }
        }

        CCDirector::drawScene();
    }
};
