#pragma once
#include <SDL.h>
#include "Singleton.h"
//
#include "GameObject.h"
// "GuiComponent.h"

namespace dae
{
	class Texture2D;
	/**
	 * Simple RAII wrapper for the SDL renderer
	 */ 
	class Renderer final : public Singleton<Renderer>
	{
		SDL_Renderer* m_renderer{};
		SDL_Window* m_window{};
		SDL_Color m_clearColor{};	
	public:
		void Init(SDL_Window* window);
		void Render() const;
		void Destroy();

		void RenderTexture(const Texture2D& texture, float x, float y) const;
		void RenderTexture(const Texture2D& texture, float x, float y, float width, float height) const;
		void RenderTexture(const Texture2D& texture, float x, float y, float width, float height, const SDL_Rect* srcRect) const
		{
			SDL_Rect dst{};
			dst.x = static_cast<int>(x);
			dst.y = static_cast<int>(y);
			dst.w = static_cast<int>(width);
			dst.h = static_cast<int>(height);

			SDL_RenderCopy(GetSDLRenderer(), texture.GetSDLTexture(), srcRect, &dst);
		}


		//void RegisterGuiComponent(const GuiComponent* guiComponent);
		//void UnregisterGuiComponent(const GuiComponent* guiComponent);

		SDL_Renderer* GetSDLRenderer() const;

		const SDL_Color& GetBackgroundColor() const { return m_clearColor; }
		void SetBackgroundColor(const SDL_Color& color) { m_clearColor = color; }

	private:
		//std::vector<const GuiComponent*> m_guiComponents;
	};
}

