#pragma once

#ifndef _INC_WINDOWS
	#include <windows.h>
#endif
#include <versionhelpers.h>

typedef LANGID (WINAPI *FN_GetThreadUILanguage)(VOID);
typedef LANGID (WINAPI *FN_SetThreadUILanguage)(LANGID);

static inline LANGID WonGetThreadUILanguage()
{
	static FN_GetThreadUILanguage s_fn = NULL;

	if (IsWindowsVistaOrGreater())
	{
		if (!s_fn) {
			FARPROC fn = GetProcAddress(GetModuleHandleA("kernel32"), "GetThreadUILanguage");
			CopyMemory(&s_fn, &fn, sizeof(fn));
		}
		if (s_fn)
			return (*s_fn)();
	}

	return LANGIDFROMLCID(GetThreadLocale());
}

static inline LANGID WonSetThreadUILanguage(LANGID LangID)
{
	static FN_SetThreadUILanguage s_fn = NULL;

	if (IsWindowsVistaOrGreater())
	{
		if (!s_fn) {
			FARPROC fn = GetProcAddress(GetModuleHandleA("kernel32"), "SetThreadUILanguage");
			CopyMemory(&s_fn, &fn, sizeof(fn));
		}
		if (s_fn)
			return (*s_fn)(LangID);
	}

	if (!SetThreadLocale(MAKELCID(LangID, SORT_DEFAULT)))
		return 0;
	return LangID;
}

#define GetThreadUILanguage WonGetThreadUILanguage
#define SetThreadUILanguage WonSetThreadUILanguage
