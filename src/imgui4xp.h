/*
 *   Imgui Starter Window for X-Plane
 *   William Good
 *
 *   This is a templete to allow you to use Imgui with X-Plane
 *
 *
 *
 *
 */

#ifndef IMGUI4XP_H
#define IMGUI4XP_H

// (Open)GL
#include "SystemGL.h"

// Standard C/C++ header
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

// X-Plane SDK header
#include "XPLMDisplay.h"
#include "XPLMGraphics.h"
#include "XPLMUtilities.h"
#include "XPLMProcessing.h"
#include "XPLMPlugin.h"
#include "XPLMDataAccess.h"
#include "XPLMUtilities.h"
#include "XPLMMenus.h"

// Dear ImGui and ImgWindow
#include "imgui.h"
#include "imgui_stdlib.h"
#include "ImgWindow.h"

// Our Window definition
#include "imgui_starter_window.h"

// Definitions for OpenFontIcons
#include "IconsFontAwesome5.h"

/// Is VR currently enabled?
extern bool vr_is_enabled;

// Window list
typedef std::shared_ptr<ImgWindow> ImgWindowSPtrTy;
typedef std::vector<ImgWindowSPtrTy> ImgWindowSPtrVecTy;
extern ImgWindowSPtrVecTy gWndList;

/// Calculate window's standard coordinates
void CalcWinCoords (int& left, int& top, int& right, int& bottom);

/// Creates another window right inside the list
void AddWindow (XPLMWindowDecoration decoration = xplm_WindowDecorationRoundRectangle,
                XPLMWindowLayer layer = xplm_WindowLayerFloatingWindows);

// First-class X-Plane commands
extern XPLMCommandRef s_cmdToggleDemo;
#if defined(IMGEE_VERSION)
extern XPLMCommandRef s_cmdToggleShowcase;
extern XPLMCommandRef s_cmdToggleUserManual;
extern XPLMCommandRef s_cmdToggleImGeeDemo;
#endif
extern XPLMCommandRef s_cmdGatherWindows;

// Plugin menu and command item indices
extern XPLMMenuID g_hPluginMenu;
extern int g_menuItemDemo;
extern int g_menuItemShowcase;
extern int g_menuItemUserManual;
extern int g_menuItemGather;

#endif // #ifndef IMGUI4XP_H
