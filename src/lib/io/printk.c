#include "../lib.h"

static int print_int(void (*putcharfn)(char), int32_t value, int32_t width,
		     bool left_align, char pad_char, int32_t precision)
{
	int count = 0;
	char digits[32];
	int pos = 0;

	bool negative = false;
	if (value < 0) {
		negative = true;
		value = -value;
	}

	do {
		digits[pos++] = '0' + (value % 10);
		value /= 10;
	} while (value > 0);

	while (pos < precision) {
		digits[pos++] = '0';
	}

	if (negative) {
		digits[pos++] = '-';
	}

	int pad_amount = width - pos;

	if (!left_align && pad_amount > 0) {
		for (int i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	for (int i = pos - 1; i >= 0; i--) {
		putcharfn(digits[i]);
		count++;
	}

	if (left_align && pad_amount > 0) {
		for (int i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	return count;
}

static int print_hex(void (*putcharfn)(char), uint32_t value, int32_t width,
		     bool left_align, char pad_char, int32_t precision)
{
	int count = 0;
	char digits[32];
	int pos = 0;
	const char *hex_chars = "0123456789abcdef";

	do {
		digits[pos++] = hex_chars[value & 0xF];
		value >>= 4;
	} while (value > 0);

	while (pos < precision) {
		digits[pos++] = '0';
	}

	int pad_amount = width - pos;

	if (!left_align && pad_amount > 0) {
		for (int32_t i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	for (int32_t i = pos - 1; i >= 0; i--) {
		putcharfn(digits[i]);
		count++;
	}

	if (left_align && pad_amount > 0) {
		for (int32_t i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	return count;
}

static int print_string(void (*putcharfn)(char), const char *str, int32_t width,
			bool left_align, char pad_char, int32_t precision)
{
	int count = 0;

	int len = 0;
	const char *p = str;
	while (*p && (precision < 0 || len < precision)) {
		len++;
		p++;
	}

	int pad_amount = width - len;

	if (!left_align && pad_amount > 0) {
		for (int i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	p = str;
	for (int i = 0; i < len; i++) {
		putcharfn(*p++);
		count++;
	}

	if (left_align && pad_amount > 0) {
		for (int i = 0; i < pad_amount; i++) {
			putcharfn(pad_char);
			count++;
		}
	}

	return count;
}

int printk(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	int total_len = 0;
	void (*putcharfn)(char) = putchar;

#ifdef KERNEL_SERIAL
	putcharfn = log_to_serial;
#endif

	while (*fmt) {
		if (*fmt != '%') {
			putcharfn(*fmt++);
			total_len++;
			continue;
		}

		fmt++;

		bool left_align = false;
		char pad_char = ' ';
		int32_t width = 0;
		int32_t precision = -1;

		while (true) {
			if (*fmt == '-') {
				left_align = true;
				fmt++;
			} else if (*fmt == '0') {
				pad_char = '0';
				fmt++;
			} else
				break;
		}

		if (*fmt >= '1' && *fmt <= '9') {
			width = 0;
			while (*fmt >= '0' && *fmt <= '9') {
				width = width * 10 + (*fmt - '0');
				fmt++;
			}
		} else if (*fmt == '*') {
			width = va_arg(args, int32_t);
			fmt++;
		}

		if (*fmt == '.') {
			fmt++;
			precision = 0;

			if (*fmt == '*') {
				precision = va_arg(args, int32_t);
				fmt++;
			} else {
				while (*fmt >= '0' && *fmt <= '9') {
					precision =
						precision * 10 + (*fmt - '0');
					fmt++;
				}
			}
		}

		switch (*fmt) {
		case 'd': { // decimal
			int32_t value = va_arg(args, int32_t);
			total_len += print_int(putcharfn, value, width,
					       left_align, pad_char, precision);
			break;
		}

		case 'x': { // hexadecimal
			uint32_t value = va_arg(args, uint32_t);
			total_len += print_hex(putcharfn, value, width,
					       left_align, pad_char, precision);
			break;
		}

		case 'p': { // pointer
			uintptr_t ptr = va_arg(args, uintptr_t);
			putcharfn('0');
			putcharfn('x');
			total_len += 2;
			total_len += print_hex(putcharfn, ptr,
					       width > 2 ? width - 2 : 0,
					       left_align, pad_char, 0);
			break;
		}

		case 's': { // string
			char *str = va_arg(args, char *);
			if (!str)
				str = "(null)";
			total_len += print_string(putcharfn, str, width,
						  left_align, pad_char,
						  precision);
			break;
		}

		case 'c': { // character
			char c = (char)va_arg(args, int32_t);

			if (width > 1) {
				if (left_align) {
					putcharfn(c);
					for (int32_t i = 1; i < width; i++)
						putcharfn(pad_char);
				} else {
					for (int32_t i = 1; i < width; i++)
						putcharfn(pad_char);
					putcharfn(c);
				}
				total_len += width;
			} else {
				putcharfn(c);
				total_len++;
			}
			break;
		}

		case '%':
			putcharfn('%');
			total_len++;
			break;

		default:
			putcharfn('%');
			putcharfn(*fmt);
			total_len += 2;
			break;
		}

		fmt++;
	}

	va_end(args);
	return total_len;
}