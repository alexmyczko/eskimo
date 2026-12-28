#ifndef __GLEXTENSIONS_H__
#define __GLEXTENSIONS_H__

// On Linux libGL exports the ARB multitexture entry points directly, so
// the system headers are enough (SDL3 port).
#include <GL/gl.h>
#include <GL/glext.h>

bool	init_extensions();

#endif
