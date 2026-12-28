//-------------------------------------------------------------------------
//
// File:		Platform.cpp
// Desc:		Small portability layer replacing the Win32 bits (SDL3 port).
//
//-------------------------------------------------------------------------
//  This file is part of Eskimo Fishing Trip game. For conditions of
//  distribution and use, see the accompanying license.txt file.
//-------------------------------------------------------------------------

#include "Platform.h"
#include <SDL3/SDL.h>
#include <vector>

void
eskimo_debug( const char* szMsg )
{
#ifdef ESKIMO_DEBUG_OUTPUT
	fputs( szMsg, stderr );
#else
	(void)szMsg;
#endif
}

void
eskimo_debugf( const char* szFormat, ... )
{
	char	szMsg[512];
	va_list	rList;
	va_start( rList, szFormat );
	vsnprintf( szMsg, sizeof( szMsg ), szFormat, rList );
	va_end( rList );
	eskimo_debug( szMsg );
}


static bool
path_exists( const std::string& sPath )
{
	return SDL_GetPathInfo( sPath.c_str(), NULL );
}

std::string
resolve_path_ci( const char* szPath )
{
	std::string	sPath( szPath ? szPath : "" );

	for( size_t i = 0; i < sPath.size(); i++ )
		if( sPath[i] == '\\' )
			sPath[i] = '/';

	if( sPath.empty() || path_exists( sPath ) )
		return sPath;

	// Walk the components and match each one case-insensitively.
	std::string	sResult;
	size_t		uPos = 0;

	if( sPath[0] == '/' ) {
		sResult = "/";
		uPos = 1;
	}

	while( uPos <= sPath.size() ) {
		size_t		uEnd = sPath.find( '/', uPos );
		if( uEnd == std::string::npos )
			uEnd = sPath.size();
		std::string	sComp = sPath.substr( uPos, uEnd - uPos );
		uPos = uEnd + 1;

		if( sComp.empty() || sComp == "." )
			continue;

		std::string	sCandidate = sResult + sComp;

		if( sComp != ".." && !path_exists( sCandidate ) ) {
			std::string	sDir = sResult.empty() ? std::string( "." ) : sResult;
			int			iCount = 0;
			char**		pEntries = SDL_GlobDirectory( sDir.c_str(), NULL, 0, &iCount );
			bool		bFound = false;
			if( pEntries ) {
				for( int i = 0; i < iCount; i++ ) {
					if( SDL_strcasecmp( pEntries[i], sComp.c_str() ) == 0 ) {
						sCandidate = sResult + pEntries[i];
						bFound = true;
						break;
					}
				}
				SDL_free( pEntries );
			}
			if( !bFound )
				return sPath;	// give up, let the caller fail normally
		}

		sResult = sCandidate;
		if( uPos <= sPath.size() )
			sResult += "/";
	}

	return sResult;
}

FILE*
fopen_ci( const char* szPath, const char* szMode )
{
	return fopen( resolve_path_ci( szPath ).c_str(), szMode );
}
