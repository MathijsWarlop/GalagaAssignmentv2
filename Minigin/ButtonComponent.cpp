#include "GameObject.h"
#include "ButtonComponent.h"
#include "InputManager.h"
#include "Renderer.h"

#include "TextRendererComponent.h"

dae::ButtonComponent::ButtonComponent(GameObject* pOwner, const std::string& text, float x, float y, std::function<void()> onClick)
	: BaseComponent(pOwner)
	, m_Text(text)
	, m_X(x)
	, m_Y(y)
	, m_OnClick(std::move(onClick))
{
	// Add text to the object
	pOwner->AddComponent<TextRendererComponent>(text, x, y);
}

void dae::ButtonComponent::Update(float)
{
	// Replace with actual input/mouse hitbox logic
	if (InputManager::GetInstance().IsMouseClicked(m_X, m_Y, m_Width, m_Height))
	{
		if (!m_WasPressed) // Simple debounce
		{
			m_OnClick();
			m_WasPressed = true;
		}
	}
	else
	{
		m_WasPressed = false;
	}
}

void dae::ButtonComponent::Render() const
{
	// The text is rendered by TextRendererComponent
	// You could draw a rectangle here if needed for visuals
}
