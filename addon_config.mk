meta:
	ADDON_NAME = ofxImGuiClay
	ADDON_DESCRIPTION = Clay flex layout rendered into ofxImGui
	ADDON_AUTHOR = ofKitty
	ADDON_TAGS = "gui" "layout"
	ADDON_URL = https://github.com/ofxyz/ofxImGuiClay

common:
	ADDON_DEPENDENCIES = ofxImGui

	ADDON_INCLUDES = include
	ADDON_INCLUDES += libs/clay

	ADDON_SOURCES = src/ImClay.cpp

	# Clay requires C++20 (designated initializers in clay.h macros).
	ADDON_CFLAGS += -std=gnu++20
