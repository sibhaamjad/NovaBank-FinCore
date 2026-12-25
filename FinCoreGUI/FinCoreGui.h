// Sibha Amjad | Wajeeha Nasir | Section: FT 3A
#pragma once

struct ImFont;

// Fonts loaded in main.cpp (left as nullptr if the Windows font files are missing).
extern ImFont* g_uiFont;
extern ImFont* g_monoFont;

// Draws the whole FinCore window; call it once per frame between NewFrame() and Render().
void DrawFinCoreUI();
