#ifndef SYS_IO_H
#define SYS_IO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "escape.h"

#include <errno.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <stdbool.h>

#define TIMEOUT_MS 100

typedef enum read_input_chunk_error_type{
    READ_INPUT_ERROR_FAILED = -3,
    READ_INPUT_ERROR_TIMEOUT,
    READ_INPUT_ERROR_EOF,
    READ_INPUT_ERROR_SUCESS = 0,
} read_input_chunk_error_type;

typedef struct console_info{
    int Rows, Cols;
    time_t CurrentTime;
} console_info;

#define INPUT_CHUNK_SIZE 64
typedef struct input_chunk{
    char bytes[INPUT_CHUNK_SIZE];
    unsigned size;
}input_chunk;


#if defined WINDOWS
typedef void* fHandle;
#define STDOUT hStdout
extern void* hStdout;
#elif defined UNIX
#include <unistd.h>
typedef int fHandle;
#define STDOUT STDOUT_FILENO
#else
#define STDOUT NULL
typedef int fHandle;
#endif

//read_result io_ReadConsoleInput();

char io_ReadByte();

void term_PrepareConsole();
console_info term_GetConsoleSystemInfo();

char *io_GetInputOutputErrorString();
void Die(const char *format, ...);

#define PrintA(str) io_WriteOutput(str, strlen(str))
int io_ReadInputChunk(input_chunk *out, int timeoutMs);

long long io_GetFileSize(const char *filePath);
long long io_ReadWholeFile(const char *filePath, char *destBuffer, unsigned maxBufferSize);
long long io_WriteWholeFile(const char *destPath, char *string, unsigned size);

fHandle io_FileOpenForWrite(const char *path);
fHandle io_FileOpenForRead(const char *path);

bool io_FileExists(const char *path);
bool io_FileCreate(const char *path);
bool io_GetHomeDir(char *outPath, size_t size);

long long io_ReadFile(fHandle f, char *destBuffer, unsigned maxBufferSize);
long long io_WriteFile(fHandle f, const char *string, unsigned size);

unsigned io_PrintOutputFormatedF(fHandle f, const char *format, ...);

int io_DirCreate(const char *path);
int io_DirCreateR(const char *path);

#define io_WriteOutput(src, size) io_WriteFile(STDOUT, src, size)
#define io_PrintOutputFormated(format, ...) io_PrintOutputFormatedF(STDOUT, format, ## __VA_ARGS__)


#ifdef __cplusplus
}
#endif

#endif /* SYS_IO_H */
