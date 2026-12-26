#include "io.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef WINDOWS
#include "win32.c"
#elif defined UNIX
#include "unix.c"
#else
#warning "Platform not defined"
#endif

static inline unsigned getInputOutputErrorCode(){
#if defined WINDOWS
    return GetLastError();
#elif defined UNIX
    return errno;
#endif
}

static inline char *getInputOutputErrorString(){
#if defined WINDOWS
    return WIN32_formatError((DWORD)getInputOutputErrorCode());
#elif defined UNIX
    return strerror(errno);
#endif
}

char *io_GetInputOutputErrorString(){
    return getInputOutputErrorString();
}

void Die(const char *format, ...){
    char str[4096];

    va_list args;
    va_start(args, format);
    vsnprintf(str, sizeof(str), format, args);
    va_end(args);

    unsigned errCode = getInputOutputErrorCode();
    char *errStr = getInputOutputErrorString();
    printf(ESC_CLEAR_SCREEN "%s : (%u) %s\n", str, errCode, errStr);

    readByte();
    exit(1);
}

unsigned io_PrintOutputFormatedF(fHandle f, const char *format, ...){
    char str[4096];
    
    va_list args;
    va_start(args, format);
    unsigned size = vsnprintf(str, sizeof(str), format, args);
    va_end(args);

    return io_WriteFile(f, str, size);
}