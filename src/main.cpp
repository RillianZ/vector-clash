#include <raylib.h>
#include <math.h>
#include "Arena.h"
#include "GameManager.h"

// Opens the window at the largest size up to the arena size that fits the monitor
static void FitWindowToMonitor()
{
#if !defined(PLATFORM_WEB)
	int monitor = GetCurrentMonitor();
	float monitorWidth = (float)GetMonitorWidth(monitor);
	float monitorHeight = (float)GetMonitorHeight(monitor);
	// leave room for the title bar and the taskbar
	float scale = fminf(1.0f, fminf(monitorWidth * 0.95f / kArenaWidth, monitorHeight * 0.88f / kArenaHeight));
	int width = (int)(kArenaWidth * scale);
	int height = (int)(kArenaHeight * scale);
	Vector2 origin = GetMonitorPosition(monitor);
	SetWindowSize(width, height);
	SetWindowPosition((int)origin.x + ((int)monitorWidth - width) / 2, (int)origin.y + ((int)monitorHeight - height) / 2);
#endif
}

int main()
{
	InitWindow(kArenaWidth, kArenaHeight, "Vector Clash");
	FitWindowToMonitor();
	SetTargetFPS(60);
#if defined(PLATFORM_WEB)
	// [web-port] Esc would end the main loop and freeze the page, so it does nothing in the browser
	SetExitKey(KEY_NULL);
#endif

	GameManager gm(kArenaWidth, kArenaHeight);

	RenderTexture2D arena = LoadRenderTexture(kArenaWidth, kArenaHeight);
	SetTextureFilter(arena.texture, TEXTURE_FILTER_BILINEAR);

	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();
		gm.Update(dt);

		BeginTextureMode(arena);
		ClearBackground(BLACK);
		gm.Draw();
		EndTextureMode();

		// Scale the arena into the window. Render textures are stored upside down, hence the negative height.
		// The colors are already blended over black, so draw them as premultiplied to keep them unchanged.
		BeginDrawing();
		ClearBackground(BLACK);
		BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
		DrawTexturePro(arena.texture,
			{ 0.0f, 0.0f, (float)kArenaWidth, -(float)kArenaHeight },
			{ 0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight() },
			{ 0.0f, 0.0f }, 0.0f, WHITE);
		EndBlendMode();
		EndDrawing();
	}

	UnloadRenderTexture(arena);
	CloseWindow();
	return 0;
}
