#pragma once
#include "Observer.h"
#include "Event.h"
#include "GameObject.h"
#include <vector>
#include <any>
#include "SceneLoaders.h"
#include "BulletStatsHolderComponent.h"

namespace dae {
    class HealthObserver : public Observer {
    public:
        HealthObserver(GameObject* playerObject, GameObject* healthUIText, const std::vector<GameObject*>& lifeIcons)
            : m_PlayerObject(playerObject), m_HealthUIText(healthUIText), m_LifeIcons(lifeIcons) {
        }

        void Notify(Event event, GameObject* object) override {
            if (!object) return;

            if (event.id == make_sdbm_hash("PlayerDied")) {
                if (m_GameOverLoaded) return;
                m_GameOverLoaded = true;

                int score = 0;
                float accuracy = 0.f;

                // Use the dying object (could be Player or EnemyPlayer)
                if (auto scoreComp = object->GetComponent<ScoreComponent>()) {
                    score = scoreComp->GetScore();
                }

                if (auto statsHolder = object->GetComponent<BulletStatsHolderComponent>()) {
                    accuracy = statsHolder->GetStatsManager().GetAccuracy();
                }

                printf("Player/EnemyPlayer died, loading Game Over screen with score %d and accuracy %.2f%%...\n", score, accuracy);
                loadGameOver(score, accuracy);
            }
            else if (event.id == make_sdbm_hash("HealthChanged")) {
                if (!event.args.empty()) {
                    int newHealth = std::any_cast<int>(event.args[0]);
                    UpdateLifeIcons(newHealth);

                    if (m_HealthUIText) {
                        if (auto textComp = m_HealthUIText->GetComponent<TextRendererComponent>()) {
                            textComp->SetText(std::to_string(newHealth - 1));
                        }
                    }
                }
            }
        }


    private:
        GameObject* m_PlayerObject;
        GameObject* m_HealthUIText;
        std::vector<GameObject*> m_LifeIcons;
        bool m_GameOverLoaded = false;

        void UpdateLifeIcons(int health) {
            const int visibleLives = std::max(0, health - 1); 

            for (size_t i = 0; i < m_LifeIcons.size(); ++i) {
                if (m_LifeIcons[i]) {
                    if (static_cast<int>(i) < visibleLives) {
                    }
                    else {
                        m_LifeIcons[i]->SetPosition(-1000.0f, -1000.0f); // Hide offscreen
                    }
                }
            }
        }
    };
}
