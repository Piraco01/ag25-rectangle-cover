// Main session's Windows shim for coolman-377's M-015F kit (not part of the kit).
// MinGW C++ programs write "\r\n" to stdout in text mode; the kit compares stdout byte-for-byte
// against LF certificates (Mac/Linux). This switches stdout to binary mode before main(), so the
// output bytes are what the program wrote. No other effect. Force-included via CXX="g++ -include <this>".
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <stdio.h>
namespace { struct M015FBinaryStdout { M015FBinaryStdout() { _setmode(_fileno(stdout), _O_BINARY); } } m015f_binary_stdout_init; }
#endif
