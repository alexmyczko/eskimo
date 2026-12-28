//-------------------------------------------------------------------------
//
// File:		GLWindowC.h
// Desc:		opengl window class (SDL3 port).
// Author:		memon <memon@inside.org>
//
//-------------------------------------------------------------------------
//	Copyright (c) 2002 Moppi Productions. All Rights Reserved.
//  This file is part of Eskimo Fishing Trip game. For conditions of 
//  distribution and use, see the accompanying license.txt file.
//  http://moppi.inside.org/
//-------------------------------------------------------------------------

#ifndef __ESKIMO_GLWINDOWC_H__
#define __ESKIMO_GLWINDOWC_H__

#include <SDL3/SDL.h>
#include <GL/gl.h>
#include "PajaTypes.h"
#include "ColorC.h"
#include "Vector2C.h"


//! Graphics device creation flags.
enum GDeviceCreateFlagsE {
	GRAPHICSDEVICE_CREATE_WINDOWED = 1,			//!< Create a window, to be used in windowed preview.
	GRAPHICSDEVICE_CREATE_FULLSCREEN,		//!< Create a full screen window for preview.
};

//! Graphics device clear flags.
enum GDeviceClearFlagsE {
	GRAPHICSDEVICE_COLORBUFFER =	0x01,	//!< Clear color buffer.
	GRAPHICSDEVICE_DEPTHBUFFER =	0x02,	//!< Clear depth buffer.
	GRAPHICSDEVICE_STENCILBUFFER =	0x04,	//!< Clear stencil buffer.
	GRAPHICSDEVICE_ACCUMBUFFER =	0x08,	//!< Clear accum buffer.
	GRAPHICSDEVICE_ALLBUFFERS =		0x0f,	//!< Clear all buffers.
};


enum GDeviceButtonE {
	MOUSE_LBUTTON	= 0x01,
	MOUSE_RBUTTON	= 0x02,
	KEYB_ESC		= 0x04,
};


class GLWindowC
{
public:
	GLWindowC();
	~GLWindowC();

	bool		init( PajaTypes::uint32 ui32Flags,
					  PajaTypes::uint32 ui32Width = 0, PajaTypes::uint32 ui32Height = 0,
					  PajaTypes::uint32 ui32BPP = 0 );
	void		destroy();
	void		flush();

	//! Pumps the SDL event queue. Returns false when the window was closed.
	bool		process_events();

	void		clear_device( PajaTypes::uint32 ui32Flags, const PajaTypes::ColorC& rColor = PajaTypes::ColorC(),
								PajaTypes::float32 f32Depth = 1.0f, PajaTypes::int32 i32Stencil = 0 );

	void		set_size( PajaTypes::int32 int32X, PajaTypes::int32 int32Y,
							PajaTypes::int32 i32Width, PajaTypes::int32 i32Height );

	SDL_Window*		get_window() const;
	SDL_GLContext	get_glrc() const;

	// viewport
	PajaTypes::int32	get_pos_x() const;
	PajaTypes::int32	get_pos_y() const;
	PajaTypes::int32	get_width() const;
	PajaTypes::int32	get_height() const;

	// mouse
	PajaTypes::int32	get_mouse_x() const;
	PajaTypes::int32	get_mouse_y() const;
	PajaTypes::int32	get_mouse_button() const;

	bool				get_pressed( PajaTypes::int32 i32Flags );

protected:
	void				update_mouse( float fX, float fY, SDL_MouseButtonFlags uButtons );
	void				update_size();

	SDL_Window*			m_pWindow;
	SDL_GLContext		m_pGLRC;
	PajaTypes::int32	m_i32WinX, m_i32WinY, m_i32WinWidth, m_i32WinHeight, m_i32BPP;

	PajaTypes::int32	m_i32MouseX, m_i32MouseY, m_i32MouseButton, m_i32Pressed;
};



#endif
