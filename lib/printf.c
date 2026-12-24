#include <omap.h>
#include <printf/printf.h>
#include <stdarg.h>

#include "console.h"

static void printf_putc(char character, void *_argument __attribute__((unused))) {
	console_write(&character, sizeof(character));
}

int vprintf(const char *format, va_list arguments) {
	return vfctprintf(printf_putc, NULL, format, arguments);
}

int printf(const char *format, ...) {
	va_list arguments;
	va_start(arguments, format);
	int length = vprintf(format, arguments);
	va_end(arguments);
	return length;
}
