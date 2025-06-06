#pragma once
#include "BaseComponent.h"
#include <memory>
#include <string>

namespace dae
{
	class Texture2D;

	class SpriteSheetComponent : public BaseComponent
	{
	public:
		SpriteSheetComponent(GameObject* owner, const std::string& texturePath, int frameWidth, int frameHeight, int totalFrames, float frameTime = 0.1f);

		void Update(float deltaTime) override;
		void Render() const override;

		void SetFrame(int frameIndex);
		void SetOffset(const float x, const float y);

		int GetCurrentFrame() const { return m_CurrentFrame; }
		int GetTotalFrames() const { return m_TotalFrames; }

		void ChangeSpriteSheet(const std::string& newTexturePath, int frameWidth, int frameHeight, int numFrames);
		void SetScale(float scale) { m_Scale = scale; }
		void SetPingPong(bool enabled);

	private:
		std::shared_ptr<Texture2D> m_Texture;
		int m_FrameWidth;
		int m_FrameHeight;
		int m_TotalFrames;
		int m_CurrentFrame = 0;
		float m_FrameTime;
		float m_ElapsedTime = 0.f;
		float m_OffsetX=0;
		float m_OffsetY=0;

		float m_Scale = 1.0f;
		
		bool m_PlayBackward = false;
		bool m_PingPong = false;

	};
}
