#include "GameObject.h"
#include "SpriteSheetComponent.h"
#include "Renderer.h"

#include "ResourceManager.h"
#include "Texture2D.h"

#include <SDL.h>

namespace dae
{
	SpriteSheetComponent::SpriteSheetComponent(GameObject* owner, const std::string& textureFile, int frameWidth, int frameHeight, int totalFrames, float frameTime)
		: BaseComponent(owner)
		, m_Texture(ResourceManager::GetInstance().LoadTexture(textureFile))
		, m_FrameWidth(frameWidth)
		, m_FrameHeight(frameHeight)
		, m_TotalFrames(totalFrames)
		, m_FrameTime(frameTime)
	{
	}

	void SpriteSheetComponent::Update(float deltaTime)
	{
		m_ElapsedTime += deltaTime;
		if (m_ElapsedTime >= m_FrameTime)
		{
			m_ElapsedTime -= m_FrameTime;

			if (m_PingPong)
			{
				if (m_PlayBackward)
				{
					--m_CurrentFrame;
					if (m_CurrentFrame <= 0)
					{
						m_CurrentFrame = 0;
						m_PlayBackward = false;
					}
				}
				else
				{
					++m_CurrentFrame;
					if (m_CurrentFrame >= m_TotalFrames - 1)
					{
						m_CurrentFrame = m_TotalFrames - 1;
						m_PlayBackward = true;
					}
				}
			}
			else
			{
				m_CurrentFrame = (m_CurrentFrame + 1) % m_TotalFrames;
			}
		}
	}


	void SpriteSheetComponent::Render() const
	{
		if (!m_Texture) return;

		const float x = GetOwner()->GetPosition().x + m_OffsetX;
		const float y = GetOwner()->GetPosition().y + m_OffsetY;


		SDL_Rect srcRect{};
		srcRect.x = m_CurrentFrame * m_FrameWidth;
		srcRect.y = 0;
		srcRect.w = m_FrameWidth;
		srcRect.h = m_FrameHeight;

		Renderer::GetInstance().RenderTexture(*m_Texture, x, y,
			m_FrameWidth * m_Scale,
			m_FrameHeight * m_Scale,
			&srcRect);
	}

	void SpriteSheetComponent::SetFrame(int frameIndex)
	{
		if (frameIndex >= 0 && frameIndex < m_TotalFrames)
		{
			m_CurrentFrame = frameIndex;
		}
	}

	void SpriteSheetComponent::SetOffset(const float x, const float y)
	{
		m_OffsetX = x;
		m_OffsetY = y;
	}

	void SpriteSheetComponent::ChangeSpriteSheet(const std::string& newTexturePath, int frameWidth, int frameHeight, int numFrames)
	{


		m_Texture = ResourceManager::GetInstance().LoadTexture(newTexturePath);
		m_FrameWidth = frameWidth;
		m_FrameHeight = frameHeight;
		m_TotalFrames = numFrames;
	}

	void SpriteSheetComponent::SetPingPong(bool enabled)
	{
		m_PingPong = enabled;
		m_PlayBackward = false; 
	}

}
