
#ifndef MC_LOG_H
#define MC_LOG_H

#define MC_LOG_PRINT_ERROR 1
#define MC_LOG_FILE_ERROR 2
#define MC_LOG_INVALID_ERROR 3
#define MC_LOG_NO_INIT_ERROR 4

#define MC_LOG_USE_CONSOLE 1
#define MC_LOG_USE_FILE 1

#ifdef _MSC_VER
#define MC_LOG_API __cdecl
#else
#define MC_LOG_API
#endif

#ifndef MC_FMT
#define MC_FMT
#define MC_PREFIX
#else
#define MC_PREFIX ": "
#endif

/* log macros */
#define mc_info(fmt, ...) mc_printf(MC_LOG_INFO, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)
#define mc_warn(fmt, ...) mc_printf(MC_LOG_WARN, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)
#define mc_error(fmt, ...) mc_printf(MC_LOG_ERROR, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)
#define mc_fatal(fmt, ...) mc_printf(MC_LOG_FATAL, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)
#define mc_debug(fmt, ...) mc_printf(MC_LOG_DEBUG, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)
#define mc_trace(fmt, ...) mc_printf(MC_LOG_TRACE, MC_FMT MC_PREFIX fmt, ##__VA_ARGS__)

enum
{
    MC_LOG_MIN_LEVEL = -1,
    MC_LOG_TRACE,
    MC_LOG_DEBUG,
	MC_LOG_INFO,
	MC_LOG_WARN,
    MC_LOG_ERROR,
    MC_LOG_FATAL,
    MC_LOG_MAX_LEVEL
};

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

int MC_LOG_API mc_log_init(int level, int console, int file, const char* file_name);
void MC_LOG_API mc_log_end();
int MC_LOG_API mc_printf(int level, const char* fmt, ...);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_LOG_H */

