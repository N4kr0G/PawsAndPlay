#pragma once

// UE 5.4 engine headers test the Clang-only __has_feature in #elif lines.
// MSVC 14.39+ (Visual Studio 17.9+) rejects that (C4668/C4067), so give MSVC a stub that reports "no feature".
// Force-included by PawsAndPlayEditor.Target.cs; harmless on the toolset Epic prefers (14.38).
#if defined(_MSC_VER) && !defined(__clang__) && !defined(__has_feature)
#define __has_feature(x) 0
#endif
