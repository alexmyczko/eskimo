//-------------------------------------------------------------------------
//
// File:		Sound.cpp
// Desc:		Minimal SDL3 audio layer replacing FMOD (SDL3 port).
//				WAV files are loaded with SDL, MP3 files are decoded with
//				libmpg123. Every voice is an SDL_AudioStream bound to the
//				output device, SDL does the mixing.
//
//-------------------------------------------------------------------------
//  This file is part of Eskimo Fishing Trip game. For conditions of
//  distribution and use, see the accompanying license.txt file.
//-------------------------------------------------------------------------

#include "Sound.h"
#include "Platform.h"
#include <SDL3/SDL.h>
#include <mpg123.h>
#include <vector>
#include <algorithm>


struct SoundSampleS {
	SDL_AudioSpec	rSpec;
	Uint8*			pData;
	Uint32			ui32Len;
	bool			bSDLAlloc;	// pData from SDL_LoadWAV (SDL_free) or new[]
};

struct SoundLoopS {
	SDL_AudioStream*	pStream;
	SoundSampleS*		pSample;
	Uint32				ui32Pos;
};


static SDL_AudioDeviceID				g_uDevice = 0;
static std::vector<SDL_AudioStream*>	g_rOneShots;


bool
sound_init()
{
	if( !SDL_InitSubSystem( SDL_INIT_AUDIO ) ) {
		eskimo_debugf( "SDL audio init failed: %s\n", SDL_GetError() );
		return false;
	}

	g_uDevice = SDL_OpenAudioDevice( SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL );
	if( !g_uDevice ) {
		eskimo_debugf( "SDL_OpenAudioDevice failed: %s\n", SDL_GetError() );
		return false;
	}

	return true;
}

void
sound_shutdown()
{
	for( size_t i = 0; i < g_rOneShots.size(); i++ )
		SDL_DestroyAudioStream( g_rOneShots[i] );
	g_rOneShots.clear();

	if( g_uDevice ) {
		SDL_CloseAudioDevice( g_uDevice );
		g_uDevice = 0;
	}
	SDL_QuitSubSystem( SDL_INIT_AUDIO );
}

void
sound_update()
{
	for( size_t i = 0; i < g_rOneShots.size(); ) {
		SDL_AudioStream*	pStream = g_rOneShots[i];
		if( SDL_GetAudioStreamQueued( pStream ) <= 0 && SDL_GetAudioStreamAvailable( pStream ) <= 0 ) {
			SDL_DestroyAudioStream( pStream );
			g_rOneShots[i] = g_rOneShots.back();
			g_rOneShots.pop_back();
		}
		else
			i++;
	}
}


static SoundSampleS*
load_mp3( const std::string& sPath )
{
	mpg123_handle*	pHandle = mpg123_new( NULL, NULL );
	if( !pHandle )
		return 0;

	mpg123_format_none( pHandle );
	const long*	pRates = 0;
	size_t		uRateCount = 0;
	mpg123_rates( &pRates, &uRateCount );
	for( size_t i = 0; i < uRateCount; i++ )
		mpg123_format( pHandle, pRates[i], MPG123_MONO | MPG123_STEREO, MPG123_ENC_SIGNED_16 );

	if( mpg123_open( pHandle, sPath.c_str() ) != MPG123_OK ) {
		mpg123_delete( pHandle );
		return 0;
	}

	long	lRate = 0;
	int		iChannels = 0, iEncoding = 0;
	if( mpg123_getformat( pHandle, &lRate, &iChannels, &iEncoding ) != MPG123_OK ) {
		mpg123_close( pHandle );
		mpg123_delete( pHandle );
		return 0;
	}
	// Lock the format so it can't change mid-stream.
	mpg123_format_none( pHandle );
	mpg123_format( pHandle, lRate, iChannels, iEncoding );

	std::vector<Uint8>	rPCM;
	unsigned char		ucBuf[16384];
	size_t				uDone = 0;
	int					iErr;

	do {
		iErr = mpg123_read( pHandle, ucBuf, sizeof( ucBuf ), &uDone );
		rPCM.insert( rPCM.end(), ucBuf, ucBuf + uDone );
	} while( iErr == MPG123_OK || iErr == MPG123_NEW_FORMAT );

	mpg123_close( pHandle );
	mpg123_delete( pHandle );

	if( rPCM.empty() )
		return 0;

	SoundSampleS*	pSample = new SoundSampleS;
	pSample->rSpec.format = SDL_AUDIO_S16;
	pSample->rSpec.channels = iChannels;
	pSample->rSpec.freq = (int)lRate;
	pSample->ui32Len = (Uint32)rPCM.size();
	pSample->pData = new Uint8[rPCM.size()];
	pSample->bSDLAlloc = false;
	memcpy( pSample->pData, &rPCM[0], rPCM.size() );
	return pSample;
}

SoundSampleS*
sound_load( const char* szName )
{
	std::string	sPath = resolve_path_ci( szName );

	const char*	szExt = strrchr( sPath.c_str(), '.' );
	if( szExt && SDL_strcasecmp( szExt, ".mp3" ) == 0 )
		return load_mp3( sPath );

	SoundSampleS*	pSample = new SoundSampleS;
	if( !SDL_LoadWAV( sPath.c_str(), &pSample->rSpec, &pSample->pData, &pSample->ui32Len ) ) {
		eskimo_debugf( "SDL_LoadWAV(%s) failed: %s\n", sPath.c_str(), SDL_GetError() );
		delete pSample;
		return 0;
	}
	pSample->bSDLAlloc = true;
	return pSample;
}

void
sound_free( SoundSampleS* pSample )
{
	if( !pSample )
		return;
	if( pSample->bSDLAlloc )
		SDL_free( pSample->pData );
	else
		delete [] pSample->pData;
	delete pSample;
}

void
sound_play( SoundSampleS* pSample, float fGain )
{
	if( !g_uDevice || !pSample )
		return;

	SDL_AudioStream*	pStream = SDL_CreateAudioStream( &pSample->rSpec, NULL );
	if( !pStream )
		return;

	SDL_SetAudioStreamGain( pStream, fGain );
	SDL_PutAudioStreamData( pStream, pSample->pData, (int)pSample->ui32Len );
	SDL_FlushAudioStream( pStream );

	if( !SDL_BindAudioStream( g_uDevice, pStream ) ) {
		SDL_DestroyAudioStream( pStream );
		return;
	}

	g_rOneShots.push_back( pStream );
}


// Feeds the looping voice from the audio thread.
static void SDLCALL
loop_callback( void* pUserData, SDL_AudioStream* pStream, int iAdditional, int iTotal )
{
	(void)iAdditional;
	(void)iTotal;

	SoundLoopS*		pLoop = (SoundLoopS*)pUserData;
	SoundSampleS*	pSample = pLoop->pSample;
	const Uint32	ui32Chunk = 16384;	// multiple of any frame size we use
	const int		iLowWater = 65536;

	while( SDL_GetAudioStreamQueued( pStream ) < iLowWater ) {
		Uint32	ui32Len = std::min( ui32Chunk, pSample->ui32Len - pLoop->ui32Pos );
		if( !SDL_PutAudioStreamData( pStream, pSample->pData + pLoop->ui32Pos, (int)ui32Len ) )
			break;
		pLoop->ui32Pos += ui32Len;
		if( pLoop->ui32Pos >= pSample->ui32Len )
			pLoop->ui32Pos = 0;
	}
}

SoundLoopS*
sound_play_loop( SoundSampleS* pSample, float fGain )
{
	if( !g_uDevice || !pSample || !pSample->ui32Len )
		return 0;

	SoundLoopS*	pLoop = new SoundLoopS;
	pLoop->pSample = pSample;
	pLoop->ui32Pos = 0;
	pLoop->pStream = SDL_CreateAudioStream( &pSample->rSpec, NULL );
	if( !pLoop->pStream ) {
		delete pLoop;
		return 0;
	}

	SDL_SetAudioStreamGain( pLoop->pStream, fGain );
	SDL_SetAudioStreamGetCallback( pLoop->pStream, loop_callback, pLoop );

	if( !SDL_BindAudioStream( g_uDevice, pLoop->pStream ) ) {
		SDL_DestroyAudioStream( pLoop->pStream );
		delete pLoop;
		return 0;
	}

	return pLoop;
}

void
sound_stop_loop( SoundLoopS* pLoop )
{
	if( !pLoop )
		return;
	SDL_DestroyAudioStream( pLoop->pStream );	// unbinds and waits for the callback
	delete pLoop;
}

void
sound_set_master_gain( float fGain )
{
	if( g_uDevice )
		SDL_SetAudioDeviceGain( g_uDevice, fGain );
}
