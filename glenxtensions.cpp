//-------------------------------------------------------------------------
//
// File:		glextensions.cpp
// Desc:		opengl extensions.
// Author:		memon <memon@inside.org>
//
//-------------------------------------------------------------------------
//	Copyright (c) 2002 Moppi Productions. All Rights Reserved.
//  This file is part of Eskimo Fishing Trip game. For conditions of 
//  distribution and use, see the accompanying license.txt file.
//  http://moppi.inside.org/
//-------------------------------------------------------------------------

#include "glextensions.h"
#include <string.h>
#include <stdio.h>


static bool		g_bMultiTexture = false;


bool
init_extensions()
{
	if( !g_bMultiTexture ) {

		const char*	szVersion = (const char*)glGetString( GL_VERSION );
		const char*	szExtensions = (const char*)glGetString( GL_EXTENSIONS );
		int			iMajor = 0, iMinor = 0;

		if( szVersion )
			sscanf( szVersion, "%d.%d", &iMajor, &iMinor );

		// Multitexture and texture_env_combine are core since OpenGL 1.3.
		bool	bCore13 = (iMajor > 1) || (iMajor == 1 && iMinor >= 3);
		bool	bExt = szExtensions && strstr( szExtensions, "GL_ARB_multitexture" ) != 0 &&
					   ( strstr( szExtensions, "GL_EXT_texture_env_combine" ) != 0 ||
						 strstr( szExtensions, "GL_ARB_texture_env_combine" ) != 0 );

		g_bMultiTexture = bCore13 || bExt;
	}

	return g_bMultiTexture;
}
