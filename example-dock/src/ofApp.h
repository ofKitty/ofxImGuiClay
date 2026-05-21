#pragma once

#include "ofMain.h"
#include "ofxImGui.h"
#include "ofxImGuiClay.h"

#include <functional>

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void exit() override;
	void draw() override;

private:
	void saveStyleReference();
	void applyUiScale(float scale);
	void syncClayFontSlot();
	float queryDisplayScale() const;

	void buildSolidPanel(const char* fillId, Clay_Color fillColor);
	void buildCreamPanel();
	void renderClayInWindow(const std::function<void()>& build);
	void drawClayDockWindow(const char* title, const std::function<void()>& build);
	void setupInitialDockLayout(ImGuiID dockspaceId);
	void drawDockSpaceAndPanels();
	void drawImGuiControls();

	static constexpr float kUiScaleMin = 0.5f;
	static constexpr float kUiScaleMax = 4.f;

	ofxImGui::Gui gui;
	ImClay::Context clayCtx {};
	ImClay::FontSlot clayFont {nullptr, 16.f};

	bool imguiReady = false;
	int clickCount = 0;
	char nameBuf[64] = "ImClay";
	float gapSlider = 12.f;
	float uiScale = 1.f;
	float lastAppliedScale = -1.f;
	float pendingUiScale = 1.f;

	ImGuiStyle styleRef {};
	float styleRefFontSizeBase = 0.f;
	bool styleRefSaved = false;
	uint16_t gapPx = 12;
	float uiScaleEffective = 1.f;
	bool dockLayoutBuilt = false;
	int dockSetupDelay = 0;
};
