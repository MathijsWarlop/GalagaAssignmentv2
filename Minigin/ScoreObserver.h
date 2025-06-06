#pragma once
#include "Observer.h"
#include "Event.h"
#include "GameObject.h"
#include "TextRendererComponent.h"
#include <any>
#include <string>

namespace dae {
    class ScoreObserver : public Observer {
    public:
        explicit ScoreObserver(GameObject* textObject)
            : m_TextObject(textObject), m_LastScore(-1) {
        }

        void Notify(Event event, GameObject* object) override {
            if (!object || !m_TextObject) return;

            if (event.id == make_sdbm_hash("ScoreChanged")) {
                if (!event.args.empty()) {
                    int newScore = std::any_cast<int>(event.args[0]);
                    if (newScore != m_LastScore) {
                        HandleScoreChanged(newScore);
                        m_LastScore = newScore;
                    }
                }
            }
        }

    private:
        void HandleScoreChanged(int newScore) {
            auto textRenderer = m_TextObject->GetComponent<TextRendererComponent>();
            if (textRenderer) {
                textRenderer->SetText(std::to_string(newScore));
            }
        }

        GameObject* m_TextObject;
        int m_LastScore;
    };
}
