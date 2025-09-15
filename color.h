#ifndef COLOR_H
#define COLOR_H

// Base ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_WHITE   "\033[1;37m"

// Semantic macros
#define COLOR_SUCCESS COLOR_GREEN
#define COLOR_ERROR   COLOR_RED
#define COLOR_INFO    COLOR_CYAN
#define COLOR_HEADING COLOR_YELLOW

#endif
