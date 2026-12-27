/*
 *	Copyright 2026-2027 static - cy
 *
 *	Use of this source code without explicit permission from owner is strictly prohibited.
 */

#include "EventHandler.h"
#include "Render/Renderer.h"

#include <GLFW/glfw3.h>

namespace Base
{
	namespace
	{
		float g_ScrollY = 0.0f;

		void ScrollCallback(GLFWwindow*, double, double yoffset)
		{
			g_ScrollY += static_cast<float>(yoffset);
		}
	}

	void EventHandler::Init(GLFWwindow* window, int contentWidth, int contentHeight)
	{
		m_Window = window;
		m_ContentWidth = contentWidth;
		m_ContentHeight = contentHeight;
		glfwSetScrollCallback(window, ScrollCallback);
	}

	void EventHandler::Update()
	{
		m_ScrollY = g_ScrollY;
		g_ScrollY = 0.0f;

		m_PreviousKeys = m_CurrentKeys;

		for (int key = 0; key < kKeyCount; ++key)
		{
			m_CurrentKeys[static_cast<size_t>(key)] = glfwGetKey(m_Window, key) == GLFW_PRESS;
		}

		m_PreviousMouseButtons = m_CurrentMouseButtons;

		for (int button = 0; button < kMouseButtonCount; ++button)
		{
			m_CurrentMouseButtons[static_cast<size_t>(button)] = glfwGetMouseButton(m_Window, button) == GLFW_PRESS;
		}

		double x = 0.0;
		double y = 0.0;
		glfwGetCursorPos(m_Window, &x, &y);
		int windowWidth = 0;
		int windowHeight = 0;
		glfwGetWindowSize(m_Window, &windowWidth, &windowHeight);

		Render::Viewport viewport = Render::FitViewport(windowWidth, windowHeight, m_ContentWidth, m_ContentHeight);

		if (viewport.width > 0 && viewport.height > 0)
		{
			m_MouseX = static_cast<float>(x - viewport.x) * static_cast<float>(m_ContentWidth) / static_cast<float>(viewport.width);
			m_MouseY = static_cast<float>(y - viewport.y) * static_cast<float>(m_ContentHeight) / static_cast<float>(viewport.height);
		}
	}

	bool EventHandler::IsKeyDown(int key) const
	{
		return key >= 0 && key < kKeyCount && m_CurrentKeys[static_cast<size_t>(key)];
	}

	bool EventHandler::IsKeyPressed(int key) const
	{
		return key >= 0 && key < kKeyCount && m_CurrentKeys[static_cast<size_t>(key)] && !m_PreviousKeys[static_cast<size_t>(key)];
	}

	bool EventHandler::IsKeyReleased(int key) const
	{
		return key >= 0 && key < kKeyCount && !m_CurrentKeys[static_cast<size_t>(key)] && m_PreviousKeys[static_cast<size_t>(key)];
	}

	bool EventHandler::IsMouseButtonDown(int button) const
	{
		return glfwGetMouseButton(m_Window, button) == GLFW_PRESS;
	}

	bool EventHandler::IsMouseButtonPressed(int button) const
	{
		return button >= 0 && button < kMouseButtonCount && m_CurrentMouseButtons[static_cast<size_t>(button)] && !m_PreviousMouseButtons[static_cast<size_t>(button)];
	}
}
