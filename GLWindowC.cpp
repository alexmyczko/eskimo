//-------------------------------------------------------------------------
//
// File:		GLWindowC.cpp
// Desc:		opengl window class (SDL3 port).
// Author:		memon <memon@inside.org>
//
//-------------------------------------------------------------------------
//	Copyright (c) 2002 Moppi Productions. All Rights Reserved.
//  This file is part of Eskimo Fishing Trip game. For conditions of 
//  distribution and use, see the accompanying license.txt file.
//  http://moppi.inside.org/
//-------------------------------------------------------------------------

#include <SDL3/SDL.h>
#include <GL/gl.h>
#include <stdio.h>
#include <string>
#include "Platform.h"
#include "GLWindowC.h"


using namespace PajaTypes;


GLWindowC::GLWindowC() :
	m_pWindow( 0 ),
	m_pGLRC( 0 ),
	m_i32WinX( 0 ),
	m_i32WinY( 0 ),
	m_i32WinWidth( 0 ),
	m_i32WinHeight( 0 ),
	m_i32BPP( 0 ),
	m_i32MouseX( 0 ),
	m_i32MouseY( 0 ),
	m_i32MouseButton( 0 ),
	m_i32Pressed( 0 )
{
}

GLWindowC::~GLWindowC()
{
	if( m_pWindow )
		destroy();
}


bool
GLWindowC::init( uint32 ui32Flags, uint32 ui32Width, uint32 ui32Height, uint32 ui32BPP )
{
	if( !SDL_InitSubSystem( SDL_INIT_VIDEO ) ) {
		eskimo_debugf( "SDL video init failed: %s\n", SDL_GetError() );
		return false;
	}

	if( ui32BPP == 16 ) {
		SDL_GL_SetAttribute( SDL_GL_RED_SIZE, 5 );
		SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE, 6 );
		SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE, 5 );
	}
	else {
		SDL_GL_SetAttribute( SDL_GL_RED_SIZE, 8 );
		SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE, 8 );
		SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE, 8 );
	}
	SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 24 );
	SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1 );
	// The renderer uses the fixed function pipeline.
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_COMPATIBILITY );

	m_pWindow = SDL_CreateWindow( "The ESKIMO Fishing Trip", (int)ui32Width, (int)ui32Height,
								  SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN );
	if( !m_pWindow ) {
		eskimo_debugf( "SDL_CreateWindow failed: %s\n", SDL_GetError() );
		return false;
	}

	if( ui32Flags == GRAPHICSDEVICE_CREATE_FULLSCREEN ) {
		// Try to get a real video mode close to the requested one, so that
		// the fixed pixel size UI looks like it used to. Fall back to
		// borderless desktop fullscreen.
		SDL_DisplayID	uDisplay = SDL_GetPrimaryDisplay();
		SDL_DisplayMode	rMode;
		if( SDL_GetClosestFullscreenDisplayMode( uDisplay, (int)ui32Width, (int)ui32Height, 0.0f, false, &rMode ) )
			SDL_SetWindowFullscreenMode( m_pWindow, &rMode );
		else
			SDL_SetWindowFullscreenMode( m_pWindow, NULL );
		SDL_SetWindowFullscreen( m_pWindow, true );
	}

	m_pGLRC = SDL_GL_CreateContext( m_pWindow );
	if( !m_pGLRC ) {
		eskimo_debugf( "SDL_GL_CreateContext failed: %s\n", SDL_GetError() );
		SDL_DestroyWindow( m_pWindow );
		m_pWindow = 0;
		return false;
	}

	SDL_GL_MakeCurrent( m_pWindow, m_pGLRC );
	SDL_GL_SetSwapInterval( 1 );

	SDL_ShowWindow( m_pWindow );
	SDL_SyncWindow( m_pWindow );
	SDL_RaiseWindow( m_pWindow );

	m_i32BPP = (int32)ui32BPP;

	update_size();

	return true;
}

void
GLWindowC::destroy()
{
	if( m_pGLRC ) {
		SDL_GL_DestroyContext( m_pGLRC );
		m_pGLRC = 0;
	}
	if( m_pWindow ) {
		SDL_DestroyWindow( m_pWindow );
		m_pWindow = 0;
	}
	SDL_QuitSubSystem( SDL_INIT_VIDEO );
}

void
GLWindowC::flush()
{
	SDL_GL_SwapWindow( m_pWindow );
}

void
GLWindowC::update_size()
{
	int	iW = 0, iH = 0;
	SDL_GetWindowSizeInPixels( m_pWindow, &iW, &iH );
	if( iW > 0 && iH > 0 )
		set_size( 0, 0, iW, iH );
}

void
GLWindowC::update_mouse( float fX, float fY, SDL_MouseButtonFlags uButtons )
{
	// Convert window coordinates to pixels (they differ on high DPI displays).
	int	iWinW = 0, iWinH = 0;
	SDL_GetWindowSize( m_pWindow, &iWinW, &iWinH );
	if( iWinW > 0 && iWinH > 0 ) {
		fX *= (float)m_i32WinWidth / (float)iWinW;
		fY *= (float)m_i32WinHeight / (float)iWinH;
	}

	m_i32MouseX = (int32)fX;
	m_i32MouseY = (int32)fY;

	m_i32MouseButton = 0;
	if( uButtons & SDL_BUTTON_LMASK )
		m_i32MouseButton |= MOUSE_LBUTTON;
	if( uButtons & SDL_BUTTON_RMASK )
		m_i32MouseButton |= MOUSE_RBUTTON;
}

bool
GLWindowC::process_events()
{
	bool		bRunning = true;
	SDL_Event	rEvent;

	while( SDL_PollEvent( &rEvent ) ) {
		switch( rEvent.type ) {
		case SDL_EVENT_QUIT:
		case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
			bRunning = false;
			break;

		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
		case SDL_EVENT_WINDOW_RESIZED:
			update_size();
			break;

		case SDL_EVENT_KEY_DOWN:
			if( rEvent.key.key == SDLK_ESCAPE )
				m_i32Pressed |= (int32)KEYB_ESC;
			break;

		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			update_mouse( rEvent.button.x, rEvent.button.y, SDL_GetMouseState( NULL, NULL ) );
			if( rEvent.button.button == SDL_BUTTON_LEFT )
				m_i32Pressed |= (int32)MOUSE_LBUTTON;
			else if( rEvent.button.button == SDL_BUTTON_RIGHT )
				m_i32Pressed |= (int32)MOUSE_RBUTTON;
			break;

		case SDL_EVENT_MOUSE_BUTTON_UP:
			update_mouse( rEvent.button.x, rEvent.button.y, SDL_GetMouseState( NULL, NULL ) );
			break;

		case SDL_EVENT_MOUSE_MOTION:
			update_mouse( rEvent.motion.x, rEvent.motion.y, rEvent.motion.state );
			break;
		}
	}

	return bRunning;
}

SDL_Window*
GLWindowC::get_window() const
{
	return m_pWindow;
}

SDL_GLContext
GLWindowC::get_glrc() const
{
	return m_pGLRC;
}

int32
GLWindowC::get_pos_x() const
{
	return m_i32WinX;
}

int32
GLWindowC::get_pos_y() const
{
	return m_i32WinY;
}

int32
GLWindowC::get_width() const
{
	return m_i32WinWidth;
}

int32
GLWindowC::get_height() const
{
	return m_i32WinHeight;
}

void
GLWindowC::clear_device( uint32 ui32Flags, const ColorC& rColor, float32 f32Depth, int32 i32Stencil )
{
	GLint	iClearBits = 0;

	if( ui32Flags & GRAPHICSDEVICE_COLORBUFFER ) {
		glClearColor( rColor[0], rColor[1], rColor[2], rColor[3] );
		iClearBits |= GL_COLOR_BUFFER_BIT;
	}

	if( ui32Flags & GRAPHICSDEVICE_DEPTHBUFFER ) {
		glClearDepth( f32Depth );
		iClearBits |= GL_DEPTH_BUFFER_BIT;
	}

	if( ui32Flags & GRAPHICSDEVICE_STENCILBUFFER ) {
		glClearStencil( i32Stencil );
		iClearBits |= GL_STENCIL_BUFFER_BIT;
	}

	glClear( iClearBits );
}

void
GLWindowC::set_size( int32 i32X, int32 i32Y, int32 i32Width, int32 i32Height )
{
	glViewport( i32X, i32Y, i32Width, i32Height );
	m_i32WinX = i32X;
	m_i32WinY = i32Y;
	m_i32WinWidth = i32Width;
	m_i32WinHeight = i32Height;
}


int32
GLWindowC::get_mouse_x() const
{
	return m_i32MouseX;
}

int32
GLWindowC::get_mouse_y() const
{
	return m_i32MouseY;
}

int32
GLWindowC::get_mouse_button() const
{
	return m_i32MouseButton;
}

bool
GLWindowC::get_pressed( int32 i32Flags )
{
	if( m_i32Pressed & i32Flags ) {
		m_i32Pressed &= ~i32Flags;	// clear flags
		return true;
	}
	return false;
}
