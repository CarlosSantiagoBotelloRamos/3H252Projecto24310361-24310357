// Minimal compatibility shims so the Windows-specific code compiles on Linux
#ifndef PLATFORM_COMPAT_H
#define PLATFORM_COMPAT_H

#ifdef _WIN32
#include <windows.h>
#else
// TEXT macro used in PlaySound calls in the codebase
#define TEXT(x) x

// We define SND_ASYNC to something harmless.
#define SND_ASYNC 0

// Provide a simple no-op PlaySound so Linux builds won't fail.
// Applications may replace this with an actual audio backend (SDL_mixer, OpenAL, etc.)
static inline void PlaySound(const char* /*filename*/, void* /*hmod*/, unsigned int /*flags*/) {
    // no-op on non-Windows systems
}

#endif // _WIN32

#endif // PLATFORM_COMPAT_H
