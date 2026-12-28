//-------------------------------------------------------------------------
//
// File:		Sound.h
// Desc:		Minimal SDL3 audio layer replacing FMOD (SDL3 port).
//
//-------------------------------------------------------------------------
//  This file is part of Eskimo Fishing Trip game. For conditions of
//  distribution and use, see the accompanying license.txt file.
//-------------------------------------------------------------------------

#ifndef __ESKIMO_SOUND_H__
#define __ESKIMO_SOUND_H__

struct SoundSampleS;	// decoded PCM data
struct SoundLoopS;		// a looping, playing voice

bool			sound_init();
void			sound_shutdown();

// Call once per frame; releases finished one-shot voices.
void			sound_update();

// Loads a .wav or .mp3 file (path is resolved case-insensitively).
SoundSampleS*	sound_load( const char* szName );
void			sound_free( SoundSampleS* pSample );

// Fire-and-forget playback.
void			sound_play( SoundSampleS* pSample, float fGain = 1.0f );

// Looping playback (replaces FMOD streams).
SoundLoopS*		sound_play_loop( SoundSampleS* pSample, float fGain = 1.0f );
void			sound_stop_loop( SoundLoopS* pLoop );

void			sound_set_master_gain( float fGain );

#endif
