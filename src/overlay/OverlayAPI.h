#pragma once

class OverlayAPI {
public:
	virtual ~OverlayAPI() = default;

	virtual void BeginFrame() = 0;
	virtual void EndFrame() = 0;

	virtual void DrawDebugWindow() = 0;
};