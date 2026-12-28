//-------------------------------------------------------------------------
//
// File:		Platform.h
// Desc:		Small portability layer replacing the Win32 bits (SDL3 port).
//
//-------------------------------------------------------------------------
//  This file is part of Eskimo Fishing Trip game. For conditions of
//  distribution and use, see the accompanying license.txt file.
//-------------------------------------------------------------------------

#ifndef __ESKIMO_PLATFORM_H__
#define __ESKIMO_PLATFORM_H__

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <string>

// Debug output (replaces OutputDebugString).
void		eskimo_debug( const char* szMsg );
void		eskimo_debugf( const char* szFormat, ... );

#define OutputDebugString( s )	eskimo_debug( s )

#ifndef _WIN32
#define _snprintf	snprintf
#define _vsnprintf	vsnprintf
#define _stricmp	strcasecmp
#include <strings.h>
#endif

// Resolves a data path the way Windows would: backslashes are treated as
// directory separators and every path component is matched case-insensitively.
// Returns the path as it exists on disk, or the normalized input if not found.
std::string	resolve_path_ci( const char* szPath );

// fopen() that goes through resolve_path_ci().
FILE*		fopen_ci( const char* szPath, const char* szMode );

#endif
