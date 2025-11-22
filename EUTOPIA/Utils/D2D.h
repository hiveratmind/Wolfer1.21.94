#pragma once
#include <d3d11.h>
#include <d3d12.h>
#include <d3d11on12.h>
#include <d2d1_3.h>
#include <dxgi1_4.h>
#include <dwrite_3.h>

#include <string>

#include "Maths.h"
#include "ColorUtil.h"

namespace D2D {
	extern float deltaTime;
	    enum class CornerRoundType {
        None,
        BottomOnly,
        TopOnly,
        Full,
        SidesOnly,
        Left,
        Right
    };

	void NewFrame(IDXGISwapChain3* swapChain, ID3D11Device* d3d11Device, float fxdpi);
	void EndFrame();
	void Render();
	void Clean();
	void Flush();

	extern Vec2<float> mousePos;
	Vec2<float> getWindowSize();
	void drawText(const Vec2<float>& textPos, const std::string& textStr, const UIColor& color, float textSize = 1.f, bool storeTextLayout = true);
	float getTextWidth(const std::string& textStr, float textSize = 1.f, bool storeTextLayout = true);
	float getTextHeight(const std::string& textStr, float textSize = 1.f, bool storeTextLayout = true);
	void drawLine(const Vec2<float>& startPos, const Vec2<float>& endPos, const UIColor& color, float width = 1.f);
	void drawRectangle(const Vec4<float>& rect, const UIColor& color, float width, float rounding = 0.0f, CornerRoundType roundType = CornerRoundType::None);
    void fillRectangle(const Vec4<float>& rect, const UIColor& color, float rounding = 0.0f, CornerRoundType roundType = CornerRoundType::None);
	void drawCircle(const Vec2<float>& centerPos, const UIColor& color, float radius, float width = 1.f);
	void fillCircle(const Vec2<float>& centerPos, const UIColor& color, float radius);
	void addBlur(const Vec4<float>& rect, float strength, bool flush = true);

	void lookAt(float viewMatrix[4][4], const Vec3<float>& eye, const Vec3<float>& center, const Vec3<float>& up);
	void perspective(float projectionMatrix[4][4], float fov, float aspect, float zNear, float zFar);

	void fillTriangle(const Vec2<float>& p1, const Vec2<float>& p2, const Vec2<float>& p3, const UIColor& color);
    void drawTriangle(const Vec2<float>& p1, const Vec2<float>& p2, const Vec2<float>& p3, const UIColor& color, float strokeWidth = 1.0f);
    void PushAxisAlignedClip(const Vec4<float>& rect, bool aliased);
    void PopAxisAlignedClip();
	
	void fillRectGradient(const Vec4<float>& rect, const UIColor& color1, const UIColor& color2, float rounding, CornerRoundType roundType);
};
