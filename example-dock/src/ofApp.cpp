#include "ofApp.h"

#include "imgui.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstring>

// Short names avoid Windows GDI macros (blue, black, white, color, etc.)
struct DockPalette {
	static constexpr Clay_Color grout{220, 218, 210, 255};
	static constexpr Clay_Color salmonFill{216, 138, 117, 255};
	static constexpr Clay_Color mustardFill{197, 163, 77, 255};
	static constexpr Clay_Color creamFill{232, 228, 217, 255};
	static constexpr Clay_Color tealFill{77, 155, 142, 255};
	static constexpr Clay_Color navyFill{122, 139, 184, 255};
	static constexpr Clay_Color inkFill{18, 18, 18, 255};
};

namespace {

Clay_ElementId idFromFillKey(const char* key) {
	Clay_String keyStr {true, (int32_t)std::strlen(key), key};
	return Clay__HashString(keyStr, 0);
}

Clay_LayoutConfig growFillLayout(uint16_t pad, Clay_LayoutDirection direction) {
	Clay_LayoutConfig layout {};
	layout.sizing.width = CLAY_SIZING_GROW(0);
	layout.sizing.height = CLAY_SIZING_GROW(0);
	layout.padding = CLAY_PADDING_ALL(pad);
	layout.layoutDirection = direction;
	return layout;
}

Clay_TextElementConfig textConfig(Clay_Color textColor, uint16_t fontSize) {
	Clay_TextElementConfig cfg {};
	cfg.textColor = textColor;
	cfg.fontSize = fontSize;
	return cfg;
}

} // namespace

float ofApp::queryDisplayScale() const {
	ImGuiIO& io = ImGui::GetIO();
	const float fb = std::max(io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
	const float resScale = ofGetHeight() > 0 ? (float)ofGetHeight() / 1080.f : 1.f;
	const float scale = std::max(fb, resScale);
	return std::clamp(scale, kUiScaleMin, kUiScaleMax);
}

void ofApp::saveStyleReference() {
	styleRef = ImGui::GetStyle();
	styleRefFontSizeBase = styleRef.FontSizeBase;
	styleRefSaved = true;
}

void ofApp::applyUiScale(float scale) {
	scale = std::clamp(scale, kUiScaleMin, kUiScaleMax);
	uiScaleEffective = scale;

	if (!styleRefSaved) {
		saveStyleReference();
	}

	const float baseFontPx = styleRefFontSizeBase > 0.f ? styleRefFontSizeBase : 16.f;

	ImGuiStyle& style = ImGui::GetStyle();
	style = styleRef;
	style.ScaleAllSizes(scale);
	style.FontScaleMain = scale;
	style.FontSizeBase = baseFontPx;

	clayFont.size = baseFontPx * scale;
}

void ofApp::syncClayFontSlot() {
	ImGuiIO& io = ImGui::GetIO();
	if (io.Fonts->Fonts.Size > 0) {
		clayFont.font = io.Fonts->Fonts[0];
		ImClay::SetMeasureFonts(clayCtx, &clayFont, 1);
	}
}

void ofApp::buildSolidPanel(const char* fillId, Clay_Color fillColor) {
	Clay_ElementDeclaration decl {};
	decl.layout = growFillLayout(gapPx, CLAY_LEFT_TO_RIGHT);
	decl.backgroundColor = fillColor;
	CLAY(idFromFillKey(fillId), decl) {}
}

void ofApp::buildCreamPanel() {
	const uint16_t pad = (uint16_t)(16.f * uiScaleEffective + 0.5f);
	Clay_ElementDeclaration decl {};
	decl.layout = growFillLayout(pad, CLAY_TOP_TO_BOTTOM);
	decl.backgroundColor = DockPalette::creamFill;
	CLAY(CLAY_ID("Cream.Fill"), decl) {
		CLAY_TEXT(
			CLAY_STRING("ImClay"),
			textConfig({40, 40, 44, 255}, (uint16_t)(32.f * uiScaleEffective + 0.5f)));
		CLAY_TEXT(
			CLAY_STRING("ofxImGuiClay dock demo"),
			textConfig({90, 88, 82, 255}, (uint16_t)(18.f * uiScaleEffective + 0.5f)));
	}
}

void ofApp::renderClayInWindow(const std::function<void()>& build) {
	const ImVec2 avail = ImGui::GetContentRegionAvail();
	const int w = (int)std::floor(avail.x);
	const int h = (int)std::floor(avail.y);
	if (w <= 0 || h <= 0) {
		return;
	}

	const ImVec2 origin = ImGui::GetCursorScreenPos();
	ImClay::SetLayoutDimensions(clayCtx, w, h);
	ImClay::BeginLayout(clayCtx);
	build();
	const Clay_RenderCommandArray cmds = ImClay::EndLayout(clayCtx, ImGui::GetIO().DeltaTime);
	ImClay::Render(cmds, ImGui::GetWindowDrawList(), &clayFont, 1, origin);
	ImGui::Dummy(avail);
}

void ofApp::drawClayDockWindow(const char* title, const std::function<void()>& build) {
	ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
	ImGui::PushID(title);
	if (ImGui::Begin(title, nullptr, flags)) {
		renderClayInWindow(build);
	}
	ImGui::End();
	ImGui::PopID();
}

void ofApp::setupInitialDockLayout(ImGuiID dockspaceId) {
	ImGui::DockBuilderRemoveNode(dockspaceId);
	ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
	ImGui::DockBuilderSetNodeSize(dockspaceId, ImGui::GetMainViewport()->WorkSize);

	ImGuiID dockMain = dockspaceId;
	const ImGuiID dockLeft = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Left, 0.36f, nullptr, &dockMain);
	const ImGuiID dockRight = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Right, 0.40625f, nullptr, &dockMain);

	ImGuiID dockLeftTop = dockLeft;
	const ImGuiID dockSalmon = ImGui::DockBuilderSplitNode(dockLeftTop, ImGuiDir_Up, 0.58f, nullptr, &dockLeftTop);
	const ImGuiID dockBlackL = ImGui::DockBuilderSplitNode(dockLeftTop, ImGuiDir_Up, 0.12f, nullptr, &dockLeftTop);
	const ImGuiID dockMustardL = dockLeftTop;

	ImGuiID dockCenterTop = dockMain;
	const ImGuiID dockCream = ImGui::DockBuilderSplitNode(dockCenterTop, ImGuiDir_Up, 0.68f, nullptr, &dockCenterTop);
	const ImGuiID dockTeal = dockCenterTop;

	ImGuiID dockRightTop = dockRight;
	const ImGuiID dockMustardR = ImGui::DockBuilderSplitNode(dockRightTop, ImGuiDir_Up, 0.52f, nullptr, &dockRightTop);
	const ImGuiID dockBlackR = ImGui::DockBuilderSplitNode(dockRightTop, ImGuiDir_Up, 0.12f, nullptr, &dockRightTop);
	const ImGuiID dockBlue = dockRightTop;

	ImGui::DockBuilderDockWindow("Salmon", dockSalmon);
	ImGui::DockBuilderDockWindow("BlackL", dockBlackL);
	ImGui::DockBuilderDockWindow("MustardL", dockMustardL);
	ImGui::DockBuilderDockWindow("Cream", dockCream);
	ImGui::DockBuilderDockWindow("Teal", dockTeal);
	ImGui::DockBuilderDockWindow("MustardR", dockMustardR);
	ImGui::DockBuilderDockWindow("BlackR", dockBlackR);
	ImGui::DockBuilderDockWindow("Blue", dockBlue);
	ImGui::DockBuilderDockWindow("ImGui controls", dockCream);

	ImGui::DockBuilderFinish(dockspaceId);
}

void ofApp::drawDockSpaceAndPanels() {
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);
	ImGui::SetNextWindowViewport(viewport->ID);

	ImGuiWindowFlags hostFlags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
								 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
								 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
								 ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoBackground;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	ImGui::Begin("ImClay.DockHost", nullptr, hostFlags);
	ImGui::PopStyleVar(3);

	const ImGuiID dockspaceId = ImGui::GetID("ImClay.MainDockSpace");
	ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);

	if (!dockLayoutBuilt && ++dockSetupDelay > 1) {
		setupInitialDockLayout(dockspaceId);
		dockLayoutBuilt = true;
	}

	ImGui::End();

	drawClayDockWindow("Salmon", [this] { buildSolidPanel("Salmon.Fill", DockPalette::salmonFill); });
	drawClayDockWindow("BlackL", [this] { buildSolidPanel("BlackL.Fill", DockPalette::inkFill); });
	drawClayDockWindow("MustardL", [this] { buildSolidPanel("MustardL.Fill", DockPalette::mustardFill); });
	drawClayDockWindow("Cream", [this] { buildCreamPanel(); });
	drawClayDockWindow("Teal", [this] { buildSolidPanel("Teal.Fill", DockPalette::tealFill); });
	drawClayDockWindow("MustardR", [this] { buildSolidPanel("MustardR.Fill", DockPalette::mustardFill); });
	drawClayDockWindow("BlackR", [this] { buildSolidPanel("BlackR.Fill", DockPalette::inkFill); });
	drawClayDockWindow("Blue", [this] { buildSolidPanel("Blue.Fill", DockPalette::navyFill); });
}

void ofApp::drawImGuiControls() {
	if (ImGui::BeginMainMenuBar()) {
		if (ImGui::BeginMenu("File")) {
			if (ImGui::MenuItem("Quit", "Esc")) {
				ofExit();
			}
			ImGui::EndMenu();
		}
		if (ImGui::BeginMenu("View")) {
			ImGui::MenuItem("Docking enabled", nullptr, true, true);
			ImGui::EndMenu();
		}
		ImGui::EndMainMenuBar();
	}

	ImGui::PushID("ImGuiControls");
	if (ImGui::Begin("ImGui controls", nullptr, ImGuiWindowFlags_None)) {
		ImGui::TextUnformatted("Drag title bars to dock with any color panel.");
		ImGui::Separator();

		ImGui::InputText("Name", nameBuf, sizeof(nameBuf));
		if (ImGui::Button("Click me")) {
			++clickCount;
		}
		ImGui::SameLine();
		ImGui::Text("count = %d", clickCount);

		ImGui::SliderFloat("Gap (panel padding)", &gapSlider, 4.f, 24.f, "%.0f px");

		ImGui::SliderFloat("UI scale", &uiScale, kUiScaleMin, kUiScaleMax, "%.2f");
		ImGui::SameLine();
		if (ImGui::Button("Auto")) {
			uiScale = queryDisplayScale();
		}
		ImGui::Text("Auto scale hint: %.2f", queryDisplayScale());

		ImGui::Separator();
		ImGui::TextUnformatted("Scrollable child:");

		const float scrollH = 140.f * uiScaleEffective;
		const ImGuiChildFlags childFlags = ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeY;
		const ImGuiWindowFlags scrollFlags = ImGuiWindowFlags_HorizontalScrollbar;
		ImGui::BeginChild("controls_scroll", ImVec2(0.f, scrollH), childFlags, scrollFlags);
		for (int i = 0; i < 40; ++i) {
			ImGui::Text("Line %02d", i);
		}
		ImGui::EndChild();
	}
	ImGui::End();
	ImGui::PopID();
}

void ofApp::setup() {
	ofSetWindowTitle("ofxImGuiClay — dock demo");
	ofSetVerticalSync(true);
	ofBackground(DockPalette::grout.r, DockPalette::grout.g, DockPalette::grout.b);

	gui.iniFileName = ofToDataPath("imgui_ofxImGuiClay_dock.ini");
	const ImGuiConfigFlags flags =
		ImGuiConfigFlags_DockingEnable | ImGuiConfigFlags_NavEnableKeyboard;
	imguiReady = (gui.setup(nullptr, true, flags) != ofxImGui::SetupState::Error);
	if (imguiReady) {
		ImGui::StyleColorsDark();
		ImGuiStyle& style = ImGui::GetStyle();
		style.WindowRounding = 4.f;
		style.Colors[ImGuiCol_WindowBg].w = 0.92f;
		saveStyleReference();
	}

	if (!ImClay::Init(clayCtx, ofGetWidth(), ofGetHeight())) {
		ofLogError("ofxImGuiClay") << "ImClay::Init failed";
	}

	gapSlider = (float)gapPx;
	uiScale = 1.f;
	pendingUiScale = 1.f;
}

void ofApp::exit() {
	if (imguiReady) {
		gui.exit();
	}
	ImClay::Shutdown(clayCtx);
}

void ofApp::draw() {
	if (!imguiReady) {
		ofDrawBitmapStringHighlight("ofxImGui failed to set up.", 20, 24);
		return;
	}

	if (pendingUiScale != lastAppliedScale) {
		applyUiScale(pendingUiScale);
		lastAppliedScale = pendingUiScale;
	}

	gui.begin();
	syncClayFontSlot();

	gapPx = (uint16_t)(gapSlider * uiScaleEffective + 0.5f);

	drawDockSpaceAndPanels();
	drawImGuiControls();

	if (uiScale != pendingUiScale) {
		pendingUiScale = uiScale;
	}

	gui.end();
}
