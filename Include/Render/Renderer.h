/*
 *	Copyright 2026-2027 static - cy
 *
 *	Use of this source code without explicit permission from owner is strictly prohibited.
 */

#pragma once

#include "Render/OpenGL/GLShader.h"
#include "Render/OpenGL/GLTexture.h"

#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>

struct GLFWwindow;

namespace Render
{
	struct Color
	{
		float r = 0.0f;
		float g = 0.0f;
		float b = 0.0f;
		float a = 1.0f;
	};

	struct Viewport
	{
		int x = 0;
		int y = 0;
		int width = 0;
		int height = 0;
	};

	inline Viewport FitViewport(int areaWidth, int areaHeight, int contentWidth, int contentHeight)
	{
		if (areaWidth <= 0 || areaHeight <= 0 || contentWidth <= 0 || contentHeight <= 0)
		{
			return {};
		}

		float scale = std::min(static_cast<float>(areaWidth) / static_cast<float>(contentWidth), static_cast<float>(areaHeight) / static_cast<float>(contentHeight));
		int width = static_cast<int>(static_cast<float>(contentWidth) * scale);
		int height = static_cast<int>(static_cast<float>(contentHeight) * scale);
		return { (areaWidth - width) / 2, (areaHeight - height) / 2, width, height };
	}

	class Renderer
	{
	public:
		Renderer() = default;
		~Renderer();

		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		bool Init(int width, int height, std::string_view title);
		void Shutdown();

		bool ShouldClose() const;
		void PollEvents() const;

		void BeginFrame(const Color& clearColor, float cameraX = 0.0f, float cameraY = 0.0f, float cameraZoom = 1.0f);
		void EndFrame();

		void DrawQuad(float x, float y, float width, float height, const Color& color, float rotationDegrees = 0.0f);
		void DrawQuad(float x, float y, float width, float height, const Color& topColor, const Color& bottomColor, float rotationDegrees = 0.0f);
		void DrawQuad(float x, float y, float width, float height, const GLTexture& texture, const Color& color = Color{ 1.0f, 1.0f, 1.0f, 1.0f }, float rotationDegrees = 0.0f);
		void DrawQuad(float x, float y, float width, float height, const GLTexture& texture, float u0, float v0, float u1, float v1, const Color& color = Color{ 1.0f, 1.0f, 1.0f, 1.0f }, float rotationDegrees = 0.0f);

		int GetWidth() const { return m_Width; }
		int GetHeight() const { return m_Height; }
		GLFWwindow* GetWindow() const { return m_Window; }

	private:
		struct QuadVertex
		{
			float x, y;
			float u, v;
			float r, g, b, a;
		};

		static constexpr uint32_t kMaxQuadsPerBatch = 10000;

		void Flush();
		void PushQuad(float x, float y, float width, float height, float u0, float v0, float u1, float v1, const Color& color, uint32_t textureID, float rotationDegrees);
		void PushQuad(float x, float y, float width, float height, float u0, float v0, float u1, float v1, const Color& topColor, const Color& bottomColor, uint32_t textureID, float rotationDegrees);

		GLFWwindow* m_Window = nullptr;
		int m_Width = 0;
		int m_Height = 0;

		GLShader m_Shader;
		GLTexture m_WhiteTexture;

		uint32_t m_VAO = 0;
		uint32_t m_VBO = 0;
		uint32_t m_EBO = 0;

		std::vector<QuadVertex> m_Vertices;
		uint32_t m_QuadCount = 0;
		uint32_t m_BatchTextureID = 0;

		float m_CameraX = 0.0f;
		float m_CameraY = 0.0f;
		float m_CameraZoom = 1.0f;
	};
}
