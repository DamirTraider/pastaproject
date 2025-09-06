#pragma once
#include "Render.h"
#include <basetsd.h>

extern "C" void mechanic1hk();
extern "C" DWORD_PTR ocode;
extern "C" DWORD_PTR ocode2;
extern "C" DWORD_PTR asa[];
extern "C" DWORD_PTR fl1ag123;


extern "C" void mechanic2hk();
extern "C" DWORD_PTR mechanic2ret;

extern "C" void mechanic3hk();
extern "C" DWORD_PTR mechanic3ret;

namespace Main {
	void Init();
	void MainWindow();
	void OverlayWindow();

	void Deinit();
	void RestoreOriginalInstructions();
}