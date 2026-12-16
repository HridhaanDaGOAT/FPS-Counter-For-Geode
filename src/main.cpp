#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>

#include <chrono>
#include <cstdio>
#include <cstdint>

using namespace geode::prelude;

class $modify(CCDirector) {
    struct Fields {
        CCScene* scene = nullptr;
        CCLabelBMFont* label = nullptr;
        std::chrono::steady_clock::time_point windowStart = std::chrono::steady_clock::now();
        std::uint32_t frameCount = 0;
    };

    void drawScene() {
        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            if (m_fields->label) {
                m_fields->label->removeFromParentAndCleanup(true);
                m_fields->label = nullptr;
                m_fields->scene = nullptr;
            }
            CCDirector::drawScene();
            return;
        }

        auto* scene = this->getRunningScene();
        if (!scene) {
            CCDirector::drawScene();
            return;
        }

        if (scene != m_fields->scene || !m_fields->label) {
            m_fields->scene = scene;
            m_fields->label = CCLabelBMFont::create("FPS: --", "bigFont.fnt");
            if (m_fields->label) {
                m_fields->label->setAnchorPoint({0.f, 1.f});
                m_fields->label->setScale(0.45f);
                scene->addChild(m_fields->label, 9999);
            }
            m_fields->windowStart = std::chrono::steady_clock::now();
            m_fields->frameCount = 0;
        }

        if (m_fields->label) {
            auto const winSize = this->getWinSize();
            m_fields->label->setPosition({8.f, winSize.height - 8.f});

            ++m_fields->frameCount;
            auto const now = std::chrono::steady_clock::now();
            auto const elapsed = std::chrono::duration<double>(now - m_fields->windowStart).count();
            if (elapsed >= 0.5) {
                char text[32];
                auto const fps = static_cast<double>(m_fields->frameCount) / elapsed;
                std::snprintf(text, sizeof(text), "FPS: %.0f", fps);
                m_fields->label->setString(text);
                m_fields->windowStart = now;
                m_fields->frameCount = 0;
            }
        }

        CCDirector::drawScene();
    }
};
