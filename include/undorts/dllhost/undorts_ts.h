/*
 * UndoRTS's extension of the RTS locomotive DLL interface (ts.h).
 *
 * A DLL finds these functions as it finds RTS's own host functions: with
 * GetProcAddress on the program's module (the program the DLL is loaded
 * into: UndoRTS's DLL host). rts1.exe has none of them, so a DLL that checks
 * for NULL runs in RTS as before and shows its displays only in UndoRTS.
 *
 * The displays are documents in RML and RCSS (RmlUi) that a shape names in
 * its `<shape>.s.undorts` (Display ( ... )): a destination board on the body, a
 * screen in the cab. A DLL sets their variables ("Value" in the shape's
 * file); the document shows them through data bindings ({{Destination}}).
 * docs/train-displays.md.
 *
 * This header is self-contained (C or C++, x86 or x64) and may be copied
 * into a DLL's sources.
 */
#ifndef UNDORTS_TS_H
#define UNDORTS_TS_H

#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The extension's version (UndoRTS_ExtensionVersion's answer). */
#define UNDORTS_TS_EXTENSION 1

/* Which displays a value is for. */
#define UNDORTS_DISPLAY_CAR 0   /* the displays of the calling DLL's car: its body and its cab */
#define UNDORTS_DISPLAY_TRAIN 1 /* the displays of every car of its train (a destination on all of them) */

/*
 * Each function takes the Locomotive the DLL was given (Init, Run), the
 * scope (UNDORTS_DISPLAY_*), the display's name as its Display ( "name" )
 * gives it (case not minded) and the variable's name (case minded, as in
 * the document). A value is kept till it is set again, also before the
 * display is first drawn. They answer 1 when taken, 0 when not (an unknown
 * locomotive, a name missing).
 */
typedef int(__cdecl* UndoRTS_ExtensionVersion_t)(void);
/* A text in UTF-8. */
typedef int(__cdecl* UndoRTS_SetDisplayText_t)(const void* loco, int scope, const char* display, const char* variable,
                                               const char* utf8);
/* A text in UTF-16 (wchar_t of Windows), as RTS's own names are. */
typedef int(__cdecl* UndoRTS_SetDisplayTextW_t)(const void* loco, int scope, const wchar_t* display, const wchar_t* variable,
                                                const wchar_t* text);
/* A number. */
typedef int(__cdecl* UndoRTS_SetDisplayNumber_t)(const void* loco, int scope, const char* display, const char* variable, double value);

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef struct UndoRTS_TS {
    UndoRTS_ExtensionVersion_t ExtensionVersion;
    UndoRTS_SetDisplayText_t SetDisplayText;
    UndoRTS_SetDisplayTextW_t SetDisplayTextW;
    UndoRTS_SetDisplayNumber_t SetDisplayNumber;
} UndoRTS_TS;

/* Looks the functions up; each is NULL where the program lacks it (RTS). */
static __inline void UndoRTS_LoadTS(UndoRTS_TS* api) {
    HMODULE program = GetModuleHandleW(NULL);
    api->ExtensionVersion = (UndoRTS_ExtensionVersion_t)(void*)GetProcAddress(program, "UndoRTS_ExtensionVersion");
    api->SetDisplayText = (UndoRTS_SetDisplayText_t)(void*)GetProcAddress(program, "UndoRTS_SetDisplayText");
    api->SetDisplayTextW = (UndoRTS_SetDisplayTextW_t)(void*)GetProcAddress(program, "UndoRTS_SetDisplayTextW");
    api->SetDisplayNumber = (UndoRTS_SetDisplayNumber_t)(void*)GetProcAddress(program, "UndoRTS_SetDisplayNumber");
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* UNDORTS_TS_H */
