#ifndef MYSQL_WRAPPER_H
#define MYSQL_WRAPPER_H

// Windows-specific fixes must come FIRST
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
// Remove conflicting definitions from Windows headers
#ifdef byte
#undef byte
#endif
#ifdef minor
#undef minor
#endif
#ifdef major
#undef major
#endif
#endif

// Now include MySQL
#include <mysql.h>

#endif // MYSQL_WRAPPER_H