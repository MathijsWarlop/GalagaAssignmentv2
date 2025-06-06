#pragma once

#include "BaseComponent.h"
#include <functional>
#include <string>

namespace dae
{
	class ButtonComponent final : public BaseComponent
	{
	public:
		ButtonComponent(GameObject* pOwner, const std::string& text, float x, float y, std::function<void()> onClick);

		void Update(float deltaTime) override;
		void Render() const override;

	private:
		std::function<void()> m_OnClick;
		std::string m_Text;
		float m_X{}, m_Y{};
		float m_Width{ 150 }, m_Height{ 40 }; // Adjust to your text/button size
		bool m_WasPressed{ false };
	};
}
