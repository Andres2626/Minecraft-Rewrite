
#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif /* _MSC_VER */

#include "log.h"

#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdarg.h>

struct ctx
{
	int init;
	FILE *fp;
	int level;
	int console_enable;
	int file_enable;
};

/*
 * Use the Windows API directly to add color to the 
 * console, without using ANSI.
 */
#ifdef _WIN32
#include <Windows.h>
#define WIN32_COLOR_RESET 7

static unsigned short log_colors[MC_LOG_MAX_LEVEL] = {
	BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_INTENSITY,
	FOREGROUND_GREEN,
	FOREGROUND_BLUE,
	FOREGROUND_RED | FOREGROUND_GREEN,
	FOREGROUND_RED,
	FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY | BACKGROUND_RED
};

#else
#define ANSI_COLOR_RESET "\033[0m"

static const char* log_ansi_colors[MC_LOG_MAX_LEVEL] =
{
	"\033[1;106m",
	"\033[32m",
	"\033[34m",
	"\033[33m",
	"\033[31m",
	"\033[1;37;41m"
};
#endif

static struct ctx ctx;

static const char *log_levels_str[MC_LOG_MAX_LEVEL] =
{
	"TRACE",
	"DEBUG",
	"INFO",
	"WARN",
	"ERROR",
	"FATAL"	
};

static void get_time(struct tm *tm)
{
	time_t current_time;
	time(&current_time);

#ifdef _WIN32
	localtime_s(tm, &current_time);
#else
	localtime_r(&current_time, tm);
#endif
}

static void get_time_buff(char* buff)
{
	struct tm tm;
	get_time(&tm);
	snprintf(buff, 32, "%i/%i/%i %02d:%02d:%02d", tm.tm_mday,
		tm.tm_mon + 1,
		tm.tm_year + 1900,
		tm.tm_hour,
		tm.tm_min,
		tm.tm_sec);
}

static void print_log_time(FILE *fp)
{
	char time_buff[32];
	get_time_buff(time_buff);
	fprintf(fp, "[%s] ", time_buff);
}

static void print_log_level(FILE *fp, int level, int use_color)
{
	fprintf(fp, "[");

	if (use_color) {
#ifdef _WIN32
		HANDLE hConsole = GetStdHandle(STD_ERROR_HANDLE);
		SetConsoleTextAttribute(hConsole, log_colors[level]);
		fprintf(fp, "%s", log_levels_str[level]);
		SetConsoleTextAttribute(hConsole, WIN32_COLOR_RESET);
#else
		fprintf(fp, "%s%s%s",
			log_ansi_colors[level],
			log_levels_str[level],
			ANSI_COLOR_RESET);
#endif
	}
	else {
		fprintf(fp, "%s", log_levels_str[level]);
	}

	fprintf(fp, "] ");
}

static int log_error(int number, const char *err)
{
	fprintf(stderr, "log error %i: %s\n", number, err);
	return -number;
}

int mc_log_init(int level, int console, int file, const char* file_name)
{
	if (ctx.init)
		return log_error(MC_LOG_INVALID_ERROR, "logger already initialized");

	if (level >= MC_LOG_MAX_LEVEL || level <= MC_LOG_MIN_LEVEL)
		return log_error(MC_LOG_INVALID_ERROR, "invalid log level");

	ctx.level = level;
	ctx.console_enable = console;
	ctx.file_enable = file;

	if (file) {
		char file_buff[32];
		if (!file_name) {
			struct tm tm;
			get_time(&tm);
			snprintf(file_buff, sizeof(file_buff),
				"%04d-%02d-%02d_%02d-%02d-%02d.log",
				tm.tm_year + 1900,
				tm.tm_mon + 1,
				tm.tm_mday,
				tm.tm_hour,
				tm.tm_min,
				tm.tm_sec);
		}

		ctx.fp = fopen(file_name ? file_name : file_buff, "a+");
		if (!ctx.fp)
			return log_error(MC_LOG_FILE_ERROR, "unable to open log file");
	}

	ctx.init = 1;

	mc_printf(MC_LOG_INFO, "log: initialized");
	return 0;
}

void mc_log_end()
{	
	if (!ctx.init)
		return;

	if (ctx.fp) {
		fclose(ctx.fp);
		ctx.fp = NULL;
	}

	ctx.init = 0;
}

int mc_printf(int level, const char* fmt, ...)
{
	if (level >= MC_LOG_MAX_LEVEL || level <= MC_LOG_MIN_LEVEL)
		return log_error(MC_LOG_INVALID_ERROR, "invalid log level");

	if (!fmt) 
		return log_error(MC_LOG_INVALID_ERROR, "fmt == NULL");

	if (!ctx.init)
		return log_error(MC_LOG_NO_INIT_ERROR, "log system is not initialized");

	if (level < ctx.level)
		return 0;

	if (ctx.console_enable) {
		va_list args;
		va_start(args, fmt);
		print_log_time(stderr);
		print_log_level(stderr, level, 1);
		vfprintf(stderr, fmt, args);
		fprintf(stderr, "\n");
		va_end(args);
	}

	if (ctx.file_enable) {
		va_list args;
		va_start(args, fmt);
		print_log_time(ctx.fp);
		print_log_level(ctx.fp, level, 0);
		vfprintf(ctx.fp, fmt, args);
		fprintf(ctx.fp, "\n");

		if (level >= MC_LOG_ERROR)
			fflush(ctx.fp);

		va_end(args);
	}

	return 0;
}